# Bug report

Use this file to resume a debug session, track defects, and keep the evidence behind a fix. Record release and acceptance checks in [Testing](TESTING.md) and link them from the finding when relevant.

## During a debug session

1. Read the active findings before testing. Update the matching case when a defect is already recorded. Assign the next unused `BUG-###` ID to a new finding and keep the ID if it is closed or reopened. Reread the index before saving if other sessions may be writing to it.
2. Record what you tested, what you saw, and how to repeat it. Distinguish source inspection, reported behavior, simulator or host tests, and physical device tests. Record the exact revision or working changes, build profile, and relevant setup with each result.
3. Update the case and active index together. Add a short session entry with the affected IDs, what changed, and the next useful check. A session can close with an open finding or an inconclusive result.
4. Close a defect as fixed after the relevant retest passes. Record the fix revision and the test outcome. If you cannot perform the retest, use **Fixed, retest pending**. If a defect is duplicated or ruled out, close it with the supporting evidence or link. Reopen the same ID if it returns.

**Status.** Open, Fixed, retest pending, Deferred, or Closed. Keep deferred cases in the active index with the condition that would bring them back.

**Severity.** Critical for severe data loss or an unusable device with no practical recovery. High for a blocked core workflow or major failure. Medium for an important problem with a workaround. Low for minor or cosmetic behavior. Choose the severity based on impact and record any uncertainty in the case.

Keep credentials and raw device dumps out of Git. Link to a redacted excerpt or give the location of an ignored local artifact when it helps someone repeat the check.

Keep project findings and sessions below the entry templates. New projects inherit these instructions and start with an empty log.

<details>
<summary>Copyable entries</summary>

**Active index row**

```markdown
| [BUG-001](#bug-001) | Short title | Severity | Status | Next action |
```

Replace the example with the case ID and use its lowercase form in the link.

**Finding**

```markdown
### BUG-###

**Title.** Short description of the symptom.
**Current state.** Severity, status, and latest verification date and revision.
**Impact.** Who or what is affected. Link a requirement if applicable.
**Setup.** Revision or working changes, profile, host or board, power and transport if relevant.
**Reproduction.** Steps or command, expected behavior, observed result, and frequency if known.
**Evidence.** Date, evidence type, and result. Link a file and line, test, or sanitized log.
**Diagnosis.** Suspected cause and what would confirm it. Record a confirmed cause when supported.
**Next action.** One concrete check or fix.
**Fix and retest.** Fix revision, retest setup and result, or what is still pending.
```

**Debug session**

```markdown
### YYYY-MM-DD · Short goal

- **Scope.** Profile, revision, and board or host tested.
- **Result.** Checks that ran, outcomes, and affected BUG IDs.
- **Handoff.** Next action or missing evidence.
```

</details>

<!-- project-bug-log -->

## Active findings

| ID | Title | Severity | Status | Next action |
| --- | --- | --- | --- | --- |
| [BUG-002](#bug-002) | Button B could reset the timer at the hotspot hold threshold | Medium | Fixed, retest pending | Verify short and near-threshold holds on a C152. |
| [BUG-005](#bug-005) | Late HTTP bodies could pass the hotspot receive deadline | Medium | Fixed, retest pending | Check a timed-out request and session expiry on the watch from a second Wi-Fi client. |

## Finding details

### BUG-001

**Title.** An owner-card failure stopped companion and firmware verification.
**Current state.** Medium, Closed 2026-12-04 at `91ee515`.
**Impact.** A runner could exit before compiling the selected profiles. See [TPL-002](../00.%20Requirements/REQUIREMENTS.md).
**Evidence.** At `1288423` the verification command stopped on the first browser error. Injecting an owner-card failure into the [host regression](host/test_verification.py) now runs the companion, every selected firmware build, and the embedded-page check. The final result still reports failure.
**Fix and retest.** Checks now report failures independently. The owner-card tool distinguishes an empty DOM response from a missing print PDF. Both errors have passing regression tests. The original empty-output report did not reproduce on Chrome 158.0.8127.91 in Windows PowerShell 7.6.9, and Chrome and Edge both produced DOM, print, and screenshot artifacts in separate runs.

### BUG-002

**Title.** Button B could reset the timer instead of starting or stopping hotspot setup.
**Current state.** Medium, Fixed, retest pending on the C152. Fix `91ee515`, 2026-12-04.
**Impact.** A near-threshold hold on the hotspot profile could clear a running or paused stopwatch. See [MOD-003](../00.%20Requirements/REQUIREMENTS.md).
**Evidence.** Source and pinned M5Unified inspection showed that the old loop could first observe release after the 1.6 second threshold without ever sampling the button as held past it. [Native tests](native/test_stopwatch/test_main.cpp) now cover that release, one toggle per hold, a short reset, and millisecond counter wrap.
**Fix and retest.** The [button handler](../02.%20Implementation/firmware/include/stopwatch_modules/setup_button.h) classifies the debounced gesture on a held sample or on release. Check short presses and holds near and beyond 1.6 seconds on a running C152, confirming that only short presses reset elapsed time.

### BUG-003

**Title.** Setup could accept a valid command with trailing data or an embedded NUL in its name.
**Current state.** Medium, Closed by host parser retest 2026-12-04 at `91ee515`. Live transport acceptance remains in [Testing](TESTING.md).
**Impact.** USB and hotspot firmware could execute a command from a malformed frame. See [MOD-003](../00.%20Requirements/REQUIREMENTS.md).
**Evidence.** A temporary host harness compiled the actual setup parser with pinned ArduinoJson 7.4.3 and lightweight board stubs. The original parser accepted all three malformed cases. The revised parser rejected all three while still accepting valid hello and diagnostics requests and trailing JSON whitespace.
**Fix and retest.** The [shared parser](../02.%20Implementation/firmware/src/modules/setup.cpp) requires the entire frame to contain exactly one object plus optional whitespace. Command matching uses the parsed string length.

### BUG-004

**Title.** The hotspot companion kept stale readings and controls active after rejecting its setup key.
**Current state.** Medium, Closed by Chromium retest 2026-12-04 at `91ee515`. Live hotspot acceptance remains in [Testing](TESTING.md).
**Impact.** Owners could see stale watch readings and be unable to enter a new key without manually disconnecting. See [MOD-003](../00.%20Requirements/REQUIREMENTS.md).
**Evidence.** Chromium with a mocked watch returned a key rejection after a successful connection. The [regression](companion/companion.test.cjs) checks that the error clears the old readings, disables saving, and allows reconnection with the new key.
**Fix and retest.** The [companion](../companion/index.html) handles the key rejection as a lost connection. All six browser checks passed.

### BUG-005

**Title.** The hotspot handler could admit a request after the body receive deadline.
**Current state.** Medium, Fixed, retest pending on the C152. Fix `91ee515`, 2026-12-04.
**Impact.** The old handler could dispatch after a late final read or return a generic connection failure on socket timeout. See [MOD-003](../00.%20Requirements/REQUIREMENTS.md).
**Evidence.** The source checked the deadline before each blocking read and did not check it after the final read. The handler now checks both the complete-body deadline and the session age before queuing, and uses HTTP 408 when the body receive times out.
**Fix and retest.** Verify on live hardware that incomplete or late bodies do not change settings and that a request does not receive service once the session has expired. The pre-dispatch checks complement the main-loop session expiry check.

### BUG-006

**Title.** Unsupported feature combinations produced a build command.
**Current state.** Medium, fixed and browser-tested against the 2026-12-17 changes to `571d0c9`.
**Evidence.** Touch plus hotspot displayed the LVGL environment and command despite the missing hotspot module.
**Fix and retest.** Match every requested feature. The browser test checks all 16 combinations, reset and the static fallback.

### BUG-007

**Title.** Selector links resolved outside the published project or led to a missing file.
**Current state.** Medium, fixed and tested on staged Pages output against the 2026-12-17 changes to `571d0c9`.
**Evidence.** The root copy used `../` links. The owner card targeted a missing documentation copy.
**Fix and retest.** Generate both copies from one source. Check each target, custom paths and disabled companion links.

### BUG-008

**Title.** Documentation checks silently skipped a checkout inside a scratch directory.
**Current state.** Medium, fixed by limiting exclusions to paths relative to the project root.
**Evidence.** On `571d0c9`, an intentionally broken link under `.tmp/generated/README.md` produced zero errors.
**Fix and retest.** The nested fixture now reports the link, an unexplained diagram and a long step. Internal scratch files stay excluded.

## Debug sessions

### 2026-12-17 · Firmware selector and Pages

- **Result.** Reproduced BUG-006 and BUG-007 on `571d0c9`. Verified the fixes with Chromium and Pages fixtures.
- **Handoff.** Check both live routes after publication. BUG-002 and BUG-005 still require physical retests.

### 2026-12-04 · Independent defect report and sibling review

- **Scope.** Compared `1288423` with the reported baseline and verified changes at `91ee515`. This session used Windows, browser mocks, a pinned parser harness, native button tests, and source inspection. See [Testing](TESTING.md) for build and physical acceptance evidence.
- **Result.** Confirmed and fixed BUG-001 through BUG-005. The range from `6bd9411` to the original review head `1288423` had no firmware, PlatformIO, CI workflow, or test-source changes.
- **Sibling findings.** In Chromium, the unmodified Bear Watch companion connected to a mocked setup session. Refreshing Live Status & Logs after a key rejection displayed the error while retaining “Connected over setup Wi-Fi,” the old battery reading, and an enabled Save button. Bear Watch needs the same recovery behavior adapted to its own companion. Bear Watch, Casio, Radio Watch, Pixel Pocket Color, and Wayfinder's embedded Casio source each have a JSON parser worth checking for exact frame consumption against their own protocols. This session changed the template checkout only.
- **Handoff.** Run BUG-002 and BUG-005 on a C152 using the hotspot profile. Complete direct Chromium-to-watch USB and a separate-client hotspot session, including reconnect and expiry, plus battery-only startup and USB attach/detach.

| Report ID | Disposition |
|---|---|
| H1 | The empty-output failure did not reproduce in the reported Chrome version. Browser-to-firmware gating was confirmed separately in BUG-001. |
| H2 | The original path reported an error without saying whether DOM or PDF output was missing. Both cases now carry explicit diagnostics in BUG-001. |
| M1 | The hosted runner selects its installed Chromium version. This is a repeatability risk. Local Chrome and Edge both passed, and there was no hosted CI run in this review. |
| M2 | Confirmed and fixed in BUG-001. |
| M3 | The initial working tree contained a companion-local ignore deletion and untracked audit notes. The root ignore rule still covers `node_modules/` and project generation reads committed Git files. |
| L1 | USB diagnostic lines are best effort when the transmit buffer lacks space. The firmware updates the snapshot used in the companion before attempting to print. USB output under sustained backpressure still needs device measurements. |
| L2 | Documented M5IOE1 G4 touch reset, G5 OLED reset, and G8 OLED power from the vendor C152 pin map. The pinned M5Unified source reads charge status from M5PM1 G2. The GPIO enum starts at zero, so adding one to display its pin number is correct. |
| L3 | LVGL schedules the label refresh. The desktop replay is deterministic, and this review has no device measurement of a user-visible delay. |

The timer uses unsigned tick deltas and repeated updates at one timestamp add zero. Source inspection found no queue mismatch or authorization with a cleared key. The hotspot response headers are set on paths handled by the application. The 80-request limit counts admitted requests, the device enforces a 125 ms interval between admitted requests, and the companion waits 175 ms after a call completes before the next. Device stack margin, USB behavior under load, and display timing remain unmeasured.
