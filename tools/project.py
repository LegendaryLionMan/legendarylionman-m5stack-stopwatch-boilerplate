"""Local project status, verification, and template generation."""

import argparse
from functools import partial
import gzip
from html.parser import HTMLParser
import io
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import zipfile
from urllib.parse import unquote, urlsplit

ROOT = Path(__file__).resolve().parents[1]
STATUS_FILE = "project-status.json"
BUG_REPORT = "03. Testing/BUG_REPORT.md"
BUG_LOG_MARKER = "<!-- project-bug-log -->"
EMPTY_BUG_LOG = """

## Active findings

| ID | Title | Severity | Status | Next action |
| --- | --- | --- | --- | --- |

## Finding details

## Debug sessions
"""
STAGES = {
    "00": "00. Requirements/REQUIREMENTS.md",
    "01": "01. Planning/PLAN.md",
    "02": "02. Implementation/README.md",
    "03": "03. Testing/TESTING.md",
    "04": "04. Documentation/DEVELOPMENT.md",
    "05": "05. Go-Live/RELEASE.md",
}
MODULE_TARGETS = {
    "lvgl": "m5stack-stopwatch-lvgl",
    "power": "m5stack-stopwatch-power",
    "setup": "m5stack-stopwatch-setup",
    "setup-ap": "m5stack-stopwatch-setup-ap",
}
FIRMWARE = "02. Implementation/firmware"
HOST_TESTS = "03. Testing/host"


class QuickReference(HTMLParser):
    def __init__(self):
        super().__init__()
        self.sections = set()
        self.references = []

    def handle_starttag(self, tag, attrs):
        attributes = dict(attrs)
        if tag == "h2" and attributes.get("id"):
            self.sections.add(attributes["id"])
        if tag in {"a", "img", "link", "script"}:
            attribute = "href" if tag in {"a", "link"} else "src"
            if attributes.get(attribute):
                self.references.append((tag, attributes[attribute]))


def check_owner_card(root):
    card = QuickReference()
    card.feed((root / "quick-reference.html").read_text(encoding="utf-8"))
    if not {"controls", "usb"}.issubset(card.sections):
        raise ValueError("The owner card needs controls and USB diagnostics sections.")
    for tag, reference in card.references:
        link = urlsplit(reference)
        if link.scheme or link.netloc:
            if tag != "a":
                raise ValueError(f"The owner card needs a local asset for offline use: {reference}")
        elif link.path and not (root / unquote(link.path)).is_file():
            raise ValueError(f"Broken owner card reference: {reference}")


def read_status(root):
    state = json.loads((root / STATUS_FILE).read_text(encoding="utf-8"))
    if (
        not isinstance(state, dict)
        or state.get("kind") not in ("template", "project")
        or not isinstance(state.get("stage"), str)
        or state["stage"] not in STAGES
        or any(
            not isinstance(state.get(key), str) or not state[key].strip()
            for key in ("name", "focus")
        )
    ):
        raise ValueError(f"Invalid project fields in {STATUS_FILE}.")
    if state["kind"] == "project":
        revision = state.get("template_revision")
        if not isinstance(revision, str) or not re.fullmatch(r"[a-f0-9]{40}|[a-f0-9]{64}", revision):
            raise ValueError(f"Record the full template revision in {STATUS_FILE}.")
    return state


def write_status(root, state):
    contents = json.dumps(state, indent=2, ensure_ascii=False) + "\n"
    with tempfile.TemporaryDirectory(dir=root) as directory:
        temporary = Path(directory) / STATUS_FILE
        temporary.write_text(contents, encoding="utf-8", newline="\n")
        temporary.replace(root / STATUS_FILE)


def check(root):
    state = read_status(root)
    required = (
        "README.md",
        "quick-reference.html",
        BUG_REPORT,
        "AGENTS.md",
        "platformio.ini",
        "02. Implementation/MODULES.md",
        "companion/index.html",
        "tools/embed_companion.py",
        "tools/check_owner_card.py",
        "tools/lvgl_sdl_flags.py",
        "tools/lvgl_replay.py",
        "03. Testing/companion/package.json",
        "03. Testing/companion/package-lock.json",
        "03. Testing/companion/companion.test.cjs",
        f"{HOST_TESTS}/test_verification.py",
        f"{FIRMWARE}/include/lv_conf.h",
        f"{FIRMWARE}/include/stopwatch_modules/lvgl/timer_view.h",
        *(f"{FIRMWARE}/include/stopwatch_modules/{module}.h" for module in ("display", "power", "setup", "setup_button")),
        *(f"{FIRMWARE}/src/modules/{source}.cpp" for source in (
            "display_view", "display_native", "display_esp32", "power", "setup",
        )),
        ".agents/skills/stopwatch-project/SKILL.md",
        ".github/workflows/verify.yml",
        ".githooks/pre-push",
        "04. Documentation/GIT-WORKFLOW.md",
        *STAGES.values(),
    )
    missing = [item for item in required if not (root / item).is_file()]
    if missing:
        raise ValueError("Missing project files: " + ", ".join(missing))
    check_owner_card(root)
    return state


def reset_bug_log(checkout):
    report = checkout / BUG_REPORT
    guidance, marker, _ = report.read_text(encoding="utf-8").partition(BUG_LOG_MARKER)
    if not marker:
        raise ValueError(f"Missing project bug log marker in {BUG_REPORT}.")
    report.write_text(guidance + marker + EMPTY_BUG_LOG, encoding="utf-8", newline="\n")


def show_status(state):
    document = STAGES[state["stage"]]
    print(state["name"])
    print(f"Stage: {document.split('/')[0]}")
    print(f"Focus: {state['focus']}")
    print(f"Read: {document}")
    if "template_revision" in state:
        print(f"Template revision: {state['template_revision']}")


def run(command):
    print("Running " + subprocess.list2cmdline([str(part) for part in command]), flush=True)
    subprocess.run(command, cwd=ROOT, check=True)


def build_folder():
    return Path(os.environ.get("PLATFORMIO_BUILD_DIR", ROOT / ".pio" / "build"))


def check_embedded_companion():
    header = build_folder() / MODULE_TARGETS["setup-ap"] / "stopwatch_companion_html.h"
    generated = header.read_text(encoding="utf-8")
    encoded = bytes(int(byte, 16) for byte in re.findall(r"\b0x([0-9a-f]{2})\b", generated))
    companion = (ROOT / "companion/index.html").read_text(encoding="utf-8")
    if gzip.decompress(encoded) != companion.encode("utf-8"):
        raise ValueError("The embedded setup page differs from the desktop companion.")
    print("The embedded setup page matches the desktop companion.")


def verify_lvgl_replay(pio):
    run([pio, "run", "-e", "native-lvgl"])
    program = "program.exe" if os.name == "nt" else "program"
    executable = build_folder() / "native-lvgl" / program
    with tempfile.TemporaryDirectory(prefix="stopwatch-lvgl-") as scratch:
        run([sys.executable, "tools/lvgl_replay.py", executable, scratch])


def verify_companion_browser():
    node = shutil.which("node")
    if not node:
        raise ValueError("Install Node.js to run the companion browser checks.")
    run([node, "--test", "03. Testing/companion/companion.test.cjs"])


def verify_firmware(pio, environment):
    run([pio, "run", "-e", environment])
    if environment == MODULE_TARGETS["setup-ap"]:
        check_embedded_companion()


def verify(native_only, modules):
    check(ROOT)
    pio = shutil.which("pio") or shutil.which("platformio")
    if not pio:
        raise ValueError("Install PlatformIO Core and put pio on PATH.")
    checks = [
        ("verification workflow", partial(run, [sys.executable, "-B", "-m", "unittest", "discover", "-s", HOST_TESTS])),
        ("native timer tests", partial(run, [pio, "test", "-e", "native"])),
        ("native console demo", partial(run, [pio, "run", "-e", "native", "-t", "exec"])),
    ]
    if "lvgl" in modules:
        checks.append(("LVGL replay", partial(verify_lvgl_replay, pio)))
    if {"setup", "setup-ap"}.intersection(modules):
        checks.extend((
            ("owner card", partial(run, [sys.executable, "tools/check_owner_card.py"])),
            ("companion browser", verify_companion_browser),
        ))
    if not native_only:
        targets = ["m5stack-stopwatch"]
        targets.extend(target for module, target in MODULE_TARGETS.items() if module in modules)
        checks.extend((target, partial(verify_firmware, pio, target)) for target in targets)

    failures = []
    for name, check_one in checks:
        try:
            check_one()
        except (OSError, ValueError, subprocess.SubprocessError, EOFError) as error:
            failures.append(name)
            print(f"Failed {name}: {error}", file=sys.stderr, flush=True)
    if failures:
        raise ValueError("Failed verification checks: " + ", ".join(failures))


def new_project(name, destination):
    name = name.strip()
    if not name:
        raise ValueError("Enter a project name.")
    destination = destination.expanduser().absolute()
    if destination.exists() or destination.is_symlink():
        raise ValueError(f"Choose a new directory. Already exists: {destination}")

    revision = subprocess.check_output(
        ["git", "rev-parse", "--verify", "HEAD"], cwd=ROOT, text=True
    ).strip()
    committed_tree = subprocess.check_output(
        ["git", "archive", "--format=zip", revision], cwd=ROOT
    )
    with tempfile.TemporaryDirectory(dir=destination.parent) as directory:
        checkout = Path(directory) / "checkout"
        with zipfile.ZipFile(io.BytesIO(committed_tree)) as archive:
            archive.extractall(checkout)
        if check(checkout)["kind"] != "template":
            raise ValueError("Run new from a committed template checkout.")
        write_status(checkout, {
            "name": name,
            "kind": "project",
            "stage": "00",
            "focus": "Define the smallest user flow and its acceptance criteria.",
            "template_revision": revision,
        })
        reset_bug_log(checkout)
        check(checkout)
        subprocess.run(["git", "init", "-b", "main"], cwd=checkout, check=True)
        hook = checkout / ".githooks/pre-push"
        hook.chmod(hook.stat().st_mode | 0o111)
        subprocess.run(["git", "config", "--local", "core.hooksPath", ".githooks"], cwd=checkout, check=True)

        if os.name == "nt":
            # On Windows rename fails if the destination already exists.
            checkout.rename(destination)
        else:
            destination.mkdir()
            try:
                checkout.replace(destination)
            except OSError:
                destination.rmdir()
                raise
    print(f"Created {destination} from {revision}")


def check_generation():
    if check(ROOT)["kind"] != "template":
        print("Generation check applies to the source template.")
        return
    with tempfile.TemporaryDirectory(prefix="stopwatch-generation-") as temp:
        checkout = Path(temp) / "Generated StopWatch"
        new_project("Generation smoke test", checkout)
        state = check(checkout)
        branch = subprocess.check_output(
            ["git", "branch", "--show-current"], cwd=checkout, text=True
        ).strip()
        revision = subprocess.check_output(
            ["git", "rev-parse", "--verify", "HEAD"], cwd=ROOT, text=True
        ).strip()
        if (
            branch != "main" or state["stage"] != "00"
            or state["template_revision"] != revision or (checkout / ".pio").exists()
        ):
            raise ValueError("Generated project has unexpected Git, stage, or build state.")
        report = (checkout / BUG_REPORT).read_text(encoding="utf-8")
        if report.partition(BUG_LOG_MARKER)[2] != EMPTY_BUG_LOG:
            raise ValueError("Generated project inherited entries in the bug log.")
        hooks_path = subprocess.check_output(
            ["git", "config", "--local", "--get", "core.hooksPath"], cwd=checkout, text=True
        ).strip()
        if hooks_path != ".githooks" or not os.access(checkout / ".githooks/pre-push", os.X_OK):
            raise ValueError("Generated project did not enable its main push guard.")
        print("Generated project passed layout, module, bug report, and Git checks.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    commands.add_parser("status", help="Show the current stage and document.")
    commands.add_parser("check", help="Validate status and lifecycle files.")
    commands.add_parser("check-generation", help="Check a fresh project from the committed template.")
    stage = commands.add_parser("set-stage", help="Record a stage and its current focus.")
    stage.add_argument("stage", choices=STAGES)
    stage.add_argument("focus")
    verification = commands.add_parser("verify", help="Run native and firmware checks.")
    verification.add_argument("--native-only", action="store_true")
    verification.add_argument(
        "--module", action="append", choices=MODULE_TARGETS, default=[],
        help="Add checks for an opt-in module. Repeat to check several.",
    )
    new = commands.add_parser("new", help="Start a project from the committed template.")
    new.add_argument("name")
    new.add_argument("destination", type=Path)
    args = parser.parse_args()

    try:
        if args.command == "status":
            show_status(read_status(ROOT))
        elif args.command == "check":
            check(ROOT)
            print("Project files and status are valid.")
        elif args.command == "check-generation":
            check_generation()
        elif args.command == "set-stage":
            if not args.focus.strip():
                raise ValueError("Describe the focus of the stage.")
            state = check(ROOT)
            state.update(stage=args.stage, focus=args.focus.strip())
            write_status(ROOT, state)
            show_status(state)
        elif args.command == "verify":
            verify(args.native_only, set(args.module))
        elif args.command == "new":
            new_project(args.name, args.destination)
    except (OSError, ValueError, subprocess.CalledProcessError, zipfile.BadZipFile) as error:
        parser.exit(1, f"Project command failed: {error}\n")


if __name__ == "__main__":
    main()
