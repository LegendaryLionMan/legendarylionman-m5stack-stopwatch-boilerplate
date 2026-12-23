const assert = require("node:assert/strict");
const { existsSync, readFileSync } = require("node:fs");
const path = require("node:path");
const { pathToFileURL } = require("node:url");
const { after, before, test } = require("node:test");
const { chromium } = require("playwright-core");

const localPage = path.resolve(__dirname, "../../companion/index.html");
const localUrl = pathToFileURL(localPage).href;
const selectorFile = path.resolve(__dirname, "../../04. Documentation/firmware-selector.html");
const hotspotUrl = "http://192.168.4.1/";
const hello = { protocol: 1, minBrightness: 16, maxBrightness: 255, brightness: 128, settingsWritable: true };
const diagnostics = { batteryPercent: 67, batteryMv: 3970, vbusMv: 0, charging: null, freeDramBytes: 41000, freePsramBytes: 200000 };
let browser;

function browserPath() {
  return process.env.STOPWATCH_CHROME || process.env.CHROME_PATH || [
    process.env.ProgramFiles && path.join(process.env.ProgramFiles, "Google/Chrome/Application/chrome.exe"),
    process.env["ProgramFiles(x86)"] && path.join(process.env["ProgramFiles(x86)"], "Microsoft/Edge/Application/msedge.exe"),
    "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome",
    "/usr/bin/google-chrome",
    "/usr/bin/chromium",
    "/usr/bin/microsoft-edge",
  ].find(candidate => candidate && existsSync(candidate));
}

before(async () => {
  const executablePath = browserPath();
  assert.ok(executablePath, "Install Chromium or set STOPWATCH_CHROME to Chrome, Edge, or Chromium.");
  browser = await chromium.launch({ executablePath });
});

after(async () => {
  await browser?.close();
});

async function runPage(task, settings = {}) {
  const page = await browser.newPage({ locale: "en-US", ...settings });
  try {
    await task(page);
  } finally {
    await page.close();
  }
}

test("TPL-013: offline selector only recommends profiles matching every feature",
     { skip: !existsSync(selectorFile) }, async () => {
  const url = pathToFileURL(selectorFile).href;
  await runPage(async page => {
    const requests = [];
    await page.route(/^https?:/, route => {
      requests.push(route.request().url());
      return route.abort();
    });
    await page.goto(url);
    const features = ["touch", "power", "usb", "ap"];
    for (let mask = 0; mask < 16; mask++) {
      for (const [i, id] of features.entries()) {
        await page.locator("#need-" + id).setChecked(Boolean(mask & (1 << i)));
      }
      const conflict = Boolean(mask & 1) && mask > 1;
      assert.equal(await page.locator("#rec-cmd").isVisible(), !conflict);
      if (conflict) {
        assert.equal(await page.locator("#rec-env").isVisible(), false);
        assert.match(await page.locator("#rec-warning").innerText(), /no starter profile/i);
      } else {
        const key = mask & 8 ? "setup-ap" : mask & 4 ? "setup" : mask & 2 ? "power" : mask ? "lvgl" : "default";
        assert.equal(await page.locator("#rec-env").innerText(),
                     "m5stack-stopwatch" + (key === "default" ? "" : "-" + key));
      }
      assert.ok(await page.evaluate(() => document.documentElement.scrollWidth <= innerWidth));
    }
    await page.locator("#reset-needs").press("Enter");
    assert.equal(await page.locator("#rec-env").innerText(), "m5stack-stopwatch");
    assert.deepEqual(requests, []);
  }, { viewport: { width: 360, height: 800 } });
  await runPage(async page => {
    await page.goto(url);
    assert.equal(await page.locator("tbody tr").count(), 5);
    assert.equal(await page.locator("#rec-cmd").isVisible(), false);
    assert.equal(await page.locator("#need-touch").isVisible(), false);
    assert.match(await page.locator("body").innerText(), /SW1 hello/);
  }, { javaScriptEnabled: false });
});

async function waitForText(page, id, expected) {
  await page.waitForFunction(({ id, expected }) => document.getElementById(id).textContent === expected,
                             { id, expected });
}

function installSerialMock(config) {
  const frames = [];
  const encoder = new TextEncoder();
  const decoder = new TextDecoder();
  let readController;
  let savedValue = config.hello.brightness;
  let responseMode = "normal";
  let connected = false;
  const port = new EventTarget();
  const emit = value => readController.enqueue(encoder.encode(value));
  port.open = async options => {
    if (connected) throw new Error("The port is already open.");
    if (options.baudRate !== 115200) throw new Error("Wrong baud rate.");
    connected = true;
    port.readable = new ReadableStream({ start: controller => { readController = controller; } });
    port.writable = new WritableStream({
      write(data) {
        const frame = decoder.decode(data);
        if (!frame.startsWith("SW1 ") || !frame.endsWith("\n")) throw new Error("Invalid framing.");
        const command = JSON.parse(frame.slice(4));
        frames.push(command);
        if (responseMode === "silent") return;
        if (responseMode === "reject") {
          emit("SW1 " + JSON.stringify({ id: command.id, ok: false, error: "<img src=x onerror=alert(1)>" }) + "\n");
          return;
        }
        let dataToSend;
        switch (command.cmd) {
          case "hello":
            dataToSend = { ...config.hello, brightness: savedValue };
            if (responseMode === "unsupported") dataToSend.protocol = 2;
            break;
          case "diagnostics.get": dataToSend = config.diagnostics; break;
          case "settings.set":
            savedValue = command.brightness;
            dataToSend = { brightness: savedValue };
            break;
          default: throw new Error("Unexpected command.");
        }
        emit("[power] another serial line\nSW1 invalid json\n");
        emit("x".repeat(1050) + "SW1 " + JSON.stringify({ id: command.id, ok: true, data: {} }) + "\n");
        emit("SW1 " + JSON.stringify({ id: command.id + 400, ok: true, data: {} }) + "\n");
        const reply = "SW1 " + JSON.stringify({ id: command.id, ok: true, data: dataToSend }) + "\r\n";
        emit(reply.slice(0, 3));
        emit(reply.slice(3));
      },
    });
  };
  port.close = async () => {
    connected = false;
  };
  Object.defineProperty(navigator, "serial", {
    value: {
      requestPort: async () => {
        if (config.deny) throw new DOMException("No port", "NotFoundError");
        return port;
      },
    },
  });
  window.serialMock = {
    frames,
    allowPort() { config.deny = false; },
    setMode(mode) { responseMode = mode; },
    unplug() {
      readController.error(new Error("USB device removed"));
      port.dispatchEvent(new Event("disconnect"));
    },
  };
}

async function serialPage(page, settings = {}) {
  await page.addInitScript(installSerialMock, { hello, diagnostics, ...settings });
  await page.goto(localUrl);
}

test("USB setup correlates split replies, previews locally, and sends one save", () => runPage(async page => {
  await serialPage(page);
  await page.locator("#connect").click();
  await waitForText(page, "status", "Watch connected.");
  assert.equal(await page.locator("#battery-percent").textContent(), "67%");
  assert.equal(await page.locator("#vbus-mv").textContent(), "0 mV");
  assert.equal(await page.locator("#charging").textContent(), "—");
  assert.equal(await page.locator("#dram").textContent(), "41,000 B");
  assert.equal(await page.locator("#brightness-value").textContent(), "128");
  assert.equal(await page.locator("#save").isDisabled(), true);
  const oldOpacity = await page.locator("#preview span").evaluate(element => getComputedStyle(element).opacity);
  await page.locator("#brightness").fill("196");
  assert.equal(await page.locator("#brightness-value").textContent(), "196");
  assert.notEqual(await page.locator("#preview span").evaluate(element => getComputedStyle(element).opacity), oldOpacity);
  assert.equal(await page.evaluate(() => window.serialMock.frames.length), 2);
  await page.locator("#save").click();
  await waitForText(page, "status", "Brightness saved to the watch.");
  assert.deepEqual(await page.evaluate(() => window.serialMock.frames), [
    { cmd: "hello", id: 1 },
    { cmd: "diagnostics.get", id: 2 },
    { cmd: "settings.set", id: 3, brightness: 196 },
  ]);
  await page.locator("#disconnect").click();
  await waitForText(page, "battery-percent", "—");
  await page.locator("#connect").click();
  await waitForText(page, "status", "Watch connected.");
  assert.equal(await page.locator("#brightness-value").textContent(), "196");
}));

test("USB timeout and unplug restore connection controls and drop stale readings", () => runPage(async page => {
  await serialPage(page);
  await page.clock.install();
  await page.locator("#connect").click();
  await waitForText(page, "status", "Watch connected.");
  await page.evaluate(() => window.serialMock.setMode("silent"));
  await page.locator("#refresh").click();
  assert.equal(await page.locator("#refresh").isDisabled(), true);
  await page.clock.runFor(2600);
  await waitForText(page, "status", "The watch response timed out. Reconnect to try again.");
  await waitForText(page, "battery-percent", "—");
  await page.evaluate(() => window.serialMock.setMode("normal"));
  await page.locator("#connect").click();
  await waitForText(page, "status", "Watch connected.");
  await page.evaluate(() => window.serialMock.setMode("silent"));
  await page.locator("#refresh").click();
  await page.evaluate(() => window.serialMock.unplug());
  await waitForText(page, "status", "USB disconnected. Reconnect the watch to continue.");
  await waitForText(page, "battery-percent", "—");
}));

test("USB handles chooser denial and unsupported firmware", () => runPage(async page => {
  await serialPage(page, { deny: true });
  await page.locator("#connect").click();
  await waitForText(page, "status", "No USB port selected.");
  assert.equal(await page.locator("#connect").isEnabled(), true);
  await page.evaluate(() => {
    window.serialMock.allowPort();
    window.serialMock.setMode("unsupported");
  });
  await page.locator("#connect").click();
  await waitForText(page, "status", "This watch firmware does not support the setup page.");
}));

test("USB renders errors as plain text and leaves saved controls disabled for read-only firmware", () => runPage(async page => {
  await serialPage(page, { hello: { ...hello, settingsWritable: false } });
  await page.locator("#connect").click();
  await waitForText(page, "status", "Watch connected. Saved settings are unavailable.");
  assert.equal(await page.locator("#save").isDisabled(), true);
  await page.evaluate(() => window.serialMock.setMode("reject"));
  await page.locator("#refresh").click();
  await waitForText(page, "status", "<img src=x onerror=alert(1)>");
  assert.equal(await page.locator("#status img").count(), 0);
}));

test("Hotspot uses only the same-origin POST and discards credentials on disconnect", () => runPage(async page => {
  const key = "a".repeat(32);
  let acceptedKey = key;
  const requests = [];
  let hotspotAvailable = true;
  await page.route(hotspotUrl, route => route.fulfill({
    body: readFileSync(localPage, "utf-8"),
    contentType: "text/html",
  }));
  await page.route(hotspotUrl + "api/setup", async route => {
    if (!hotspotAvailable) return route.abort("connectionclosed");
    const request = route.request();
    const command = request.postDataJSON();
    requests.push(command);
    assert.equal(request.method(), "POST");
    assert.equal(request.headers().origin, hotspotUrl.slice(0, -1));
    assert.equal(request.headers()["content-type"], "application/json");
    if (request.headers()["x-setup-key"] !== acceptedKey) return route.fulfill({ status: 403 });
    const responses = { hello, "diagnostics.get": diagnostics, "settings.set": { brightness: command.brightness } };
    await route.fulfill({ json: { id: command.id, ok: true, data: responses[command.cmd] } });
  });
  await page.goto(hotspotUrl);
  assert.equal(await page.locator("#connect").textContent(), "Connect to hotspot");
  await page.locator("#connect").click();
  await waitForText(page, "status", "Enter the 32-character setup key from USB serial.");
  await page.locator("#key").fill("0".repeat(32));
  await page.locator("#connect").click();
  await waitForText(page, "status", "Check the setup key from the USB serial monitor.");
  await page.locator("#key").fill(key);
  await page.locator("#connect").click();
  await waitForText(page, "status", "Watch connected.");
  assert.equal(await page.locator("#key").inputValue(), "");
  await page.locator("#brightness").fill("220");
  await page.locator("#save").click();
  await waitForText(page, "status", "Brightness saved to the watch.");
  assert.deepEqual(requests, [
    { cmd: "hello", id: 1 },
    { cmd: "hello", id: 2 },
    { cmd: "diagnostics.get", id: 3 },
    { cmd: "settings.set", id: 4, brightness: 220 },
  ]);
  acceptedKey = "b".repeat(32);
  await page.locator("#refresh").click();
  await waitForText(page, "status", "Check the setup key from the USB serial monitor.");
  await waitForText(page, "battery-percent", "\u2014");
  assert.equal(await page.locator("#save").isDisabled(), true);
  await page.locator("#key").fill(acceptedKey);
  await page.locator("#connect").click();
  await waitForText(page, "status", "Watch connected.");
  hotspotAvailable = false;
  await page.locator("#refresh").click();
  await waitForText(page, "status", "The hotspot connection ended. Check the watch and reconnect.");
  await waitForText(page, "battery-percent", "—");
  assert.equal(await page.locator("#refresh").isDisabled(), true);
  assert.deepEqual(await page.evaluate(() => ({
    url: location.href, data: localStorage.length + sessionStorage.length, key: document.querySelector("#key").value,
  })), { url: hotspotUrl, data: 0, key: "" });
}));

test("Offline page fits a narrow viewport and prints", () => runPage(async page => {
  await page.addInitScript(() => Object.defineProperty(navigator, "serial", { value: undefined }));
  await page.context().setOffline(true);
  await page.goto(localUrl);
  await waitForText(page, "status", "USB setup needs a browser with Web Serial, such as desktop Chrome or Edge.");
  assert.equal(await page.locator("#connect").isDisabled(), true);
  assert.equal(await page.locator("#connect").evaluate(el => el.getBoundingClientRect().height) >= 44, true);
  assert.equal(await page.locator("main").evaluate(main => main.scrollWidth <= innerWidth), true);
  const columns = await page.locator(".columns").evaluate(element => getComputedStyle(element).gridTemplateColumns);
  assert.equal(columns.split(" ").length, 1);
  await page.emulateMedia({ media: "print" });
  assert.equal(await page.locator("#connect").isVisible(), false);
  assert.equal(await page.getByRole("heading", { name: "Watch controls" }).isVisible(), true);
  const pdf = await page.pdf({ format: "A4" });
  assert.equal(pdf.subarray(0, 4).toString("ascii"), "%PDF");
}, { viewport: { width: 360, height: 800 } }));

test("Hotspot distinguishes temporary 429/503 from terminal session end and hits 44px controls", () => runPage(async page => {
  const key = "c".repeat(32);
  let mode = "ok";
  await page.route(hotspotUrl, route => route.fulfill({
    body: readFileSync(localPage, "utf-8"),
    contentType: "text/html",
  }));
  await page.route(hotspotUrl + "api/setup", async route => {
    const command = route.request().postDataJSON();
    if (mode === "rate_limited") {
      return route.fulfill({ status: 429, json: { ok: false, reason: "rate_limited", error: "Slow down." } });
    }
    if (mode === "limit_reached") {
      return route.fulfill({ status: 429, json: { ok: false, reason: "request_limit_reached", error: "Request limit hit." } });
    }
    if (mode === "busy") {
      return route.fulfill({ status: 503, json: { ok: false, reason: "busy", error: "Watch busy." } });
    }
    if (mode === "expired") {
      return route.fulfill({ status: 503, json: { ok: false, reason: "session_expired", error: "Session ended." } });
    }
    if (mode === "legacy503") {
      return route.fulfill({ status: 503, body: "The hotspot session has ended." });
    }
    const responses = { hello, "diagnostics.get": diagnostics, "settings.set": { brightness: command.brightness } };
    await route.fulfill({ json: { id: command.id, ok: true, data: responses[command.cmd] } });
  });

  await page.goto(hotspotUrl);
  assert.equal(await page.locator("#brightness").evaluate(el => el.getBoundingClientRect().height) >= 44, true);

  await page.locator("#key").fill(key);
  await page.locator("#connect").click();
  await waitForText(page, "status", "Watch connected.");

  // Temporary 429 rate_limited keeps session & readings alive
  mode = "rate_limited";
  await page.locator("#refresh").click();
  await waitForText(page, "status", "Slow down.");
  await waitForText(page, "battery-percent", "67%");

  // Temporary 503 busy keeps session alive
  mode = "busy";
  await page.locator("#refresh").click();
  await waitForText(page, "status", "Watch busy.");
  await waitForText(page, "battery-percent", "67%");

  // Terminal 429 request_limit_reached clears readings & disables Save
  await page.locator("#brightness").fill("200");
  assert.equal(await page.locator("#save").isDisabled(), false);
  mode = "limit_reached";
  await page.locator("#save").click();
  await waitForText(page, "status", "Request limit hit.");
  await waitForText(page, "battery-percent", "\u2014");
  assert.equal(await page.locator("#save").isDisabled(), true);

  // Reconnect and hit legacy ambiguous 503 -> conservatively disconnects & clears state
  mode = "ok";
  await page.locator("#key").fill(key);
  await page.locator("#connect").click();
  await waitForText(page, "status", "Watch connected.");
  mode = "legacy503";
  await page.locator("#refresh").click();
  await waitForText(page, "battery-percent", "\u2014");
  assert.equal(await page.locator("#refresh").isDisabled(), true);
}));

test("Displays estimated battery label and optional hardware telemetry with fallback dashes", async () => {
  await runPage(async page => {
    await serialPage(page, {
      diagnostics: {
        ...diagnostics,
        panelWidth: 468,
        panelHeight: 468,
        psramBytes: 8388608,
        displayFallback: false,
        touchCapable: true,
        profile: "setup-ap",
        boardRev: "C152",
      },
    });
    await page.locator("#connect").click();
    await waitForText(page, "status", "Watch connected.");
    assert.equal(await page.locator("dt").first().textContent(), "Battery level (est.)");
    assert.equal(await page.locator("#panel-size").textContent(), "468 \u00d7 468");
    assert.equal(await page.locator("#board-profile").textContent(), "C152 (setup-ap)");
    assert.equal(await page.locator("#touch-path").textContent(), "Touch on \u00b7 Primary driver");
  });

  // Backward compatibility when older firmware omits hardware metadata
  await runPage(async page => {
    await serialPage(page, { diagnostics });
    await page.locator("#connect").click();
    await waitForText(page, "status", "Watch connected.");
    assert.equal(await page.locator("#panel-size").textContent(), "\u2014");
    assert.equal(await page.locator("#board-profile").textContent(), "\u2014");
  });
});

test("Theme toggle switches light/dark mode with 44px target and leaves hotspot storage empty", async () => {
  await runPage(async page => {
    await page.goto(localUrl);
    const btn = page.locator("#theme-toggle");
    assert.equal(await btn.evaluate(el => el.getBoundingClientRect().height) >= 44, true);
    await btn.click();
    assert.equal(await page.evaluate(() => document.documentElement.dataset.theme), "light");
    assert.equal(await btn.getAttribute("aria-pressed"), "true");
    await btn.click();
    assert.equal(await page.evaluate(() => document.documentElement.dataset.theme), "dark");
    assert.equal(await btn.getAttribute("aria-pressed"), "false");
  });

  await runPage(async page => {
    await page.route(hotspotUrl, route => route.fulfill({
      body: readFileSync(localPage, "utf-8"),
      contentType: "text/html",
    }));
    await page.goto(hotspotUrl);
    await page.locator("#theme-toggle").click();
    assert.equal(await page.evaluate(() => document.documentElement.dataset.theme), "light");
    assert.equal(await page.evaluate(() => localStorage.length + sessionStorage.length), 0);
  });
});
