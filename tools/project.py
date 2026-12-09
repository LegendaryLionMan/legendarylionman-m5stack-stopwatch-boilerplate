"""Local project status, verification, and template generation."""

import argparse
from datetime import date
from functools import partial
import gzip
from html.parser import HTMLParser
import importlib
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
TOOLS_DIR = Path(__file__).resolve().parent
if str(TOOLS_DIR) not in sys.path:
    sys.path.insert(0, str(TOOLS_DIR))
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
TESTING_REPORT = "03. Testing/TESTING.md"
EVIDENCE_LOG_MARKER = "<!-- project-evidence-log -->"
EMPTY_EVIDENCE_LOG = """

## Project evidence

For a new app, log evidence here for that app’s own revision.

| Date | Scope | Result |
| --- | --- | --- |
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


def check_skills_parity(root):
    agents_dir = root / ".agents/skills"
    github_dir = root / ".github/skills"
    if not agents_dir.is_dir() or not github_dir.is_dir():
        raise ValueError("Both .agents/skills and .github/skills directories are required.")
    agent_skills = sorted(p.name for p in agents_dir.iterdir() if p.is_dir())
    github_skills = sorted(p.name for p in github_dir.iterdir() if p.is_dir())
    if not agent_skills:
        raise ValueError("No skills found under .agents/skills.")
    if agent_skills != github_skills:
        raise ValueError(
            f"Skill directory mismatch between .agents/skills ({agent_skills}) and .github/skills ({github_skills})."
        )
    for skill in agent_skills:
        agent_skill = agents_dir / skill / "SKILL.md"
        github_skill = github_dir / skill / "SKILL.md"
        if not agent_skill.is_file() or not github_skill.is_file():
            raise ValueError(f"Missing SKILL.md for skill '{skill}'.")
        if agent_skill.read_bytes() != github_skill.read_bytes():
            raise ValueError(f"Skill drift detected between .agents/skills and .github/skills for '{skill}'.")


def check(root):
    state = read_status(root)
    required = (
        "README.md",
        "AGENTS.md",
        "CLAUDE.md",
        "GEMINI.md",
        "CHANGELOG.md",
        "LICENSE",
        "SECURITY.md",
        ".editorconfig",
        "quick-reference.html",
        BUG_REPORT,
        "platformio.ini",
        "02. Implementation/MODULES.md",
        "04. Documentation/STRUCTURE-POLICY.md",
        "companion/index.html",
        "tools/embed_companion.py",
        "tools/check_owner_card.py",
        "tools/lvgl_sdl_flags.py",
        "tools/lvgl_replay.py",
        "tools/security_audit.py",
        "03. Testing/companion/package.json",
        "03. Testing/companion/package-lock.json",
        "03. Testing/companion/companion.test.cjs",
        f"{HOST_TESTS}/test_verification.py",
        f"{HOST_TESTS}/test_lvgl_replay.py",
        f"{HOST_TESTS}/test_hygiene.py",
        f"{FIRMWARE}/include/lv_conf.h",
        f"{FIRMWARE}/include/stopwatch_modules/lvgl/timer_view.h",
        *(f"{FIRMWARE}/include/stopwatch_modules/{module}.h" for module in ("display", "power", "setup", "setup_button")),
        *(f"{FIRMWARE}/src/modules/{source}.cpp" for source in (
            "display_view", "display_native", "display_esp32", "power", "setup",
        )),
        ".agents/skills/stopwatch-project/SKILL.md",
        ".github/skills/stopwatch-project/SKILL.md",
        ".github/copilot-instructions.md",
        ".github/CONTRIBUTING.md",
        ".github/ISSUE_TEMPLATE/bug_report.md",
        ".github/ISSUE_TEMPLATE/feature_request.md",
        ".github/ISSUE_TEMPLATE/config.yml",
        ".github/workflows/verify.yml",
        ".githooks/pre-push",
        "04. Documentation/GIT-WORKFLOW.md",
        *STAGES.values(),
    )
    missing = [item for item in required if not (root / item).is_file()]
    if missing:
        raise ValueError("Missing project files: " + ", ".join(missing))
    check_owner_card(root)
    check_skills_parity(root)
    return state


def reset_bug_log(checkout):
    report = checkout / BUG_REPORT
    guidance, marker, _ = report.read_text(encoding="utf-8").partition(BUG_LOG_MARKER)
    if not marker:
        raise ValueError(f"Missing project bug log marker in {BUG_REPORT}.")
    report.write_text(guidance + marker + EMPTY_BUG_LOG, encoding="utf-8", newline="\n")


def reset_testing_log(checkout):
    testing = checkout / TESTING_REPORT
    guidance, marker, _ = testing.read_text(encoding="utf-8").partition(EVIDENCE_LOG_MARKER)
    if not marker:
        raise ValueError(f"Missing project evidence log marker in {TESTING_REPORT}.")
    testing.write_text(guidance + marker + EMPTY_EVIDENCE_LOG, encoding="utf-8", newline="\n")


def reset_changelog(checkout, name, revision):
    today = date.today().isoformat()
    contents = "\n".join([
        "# Changelog",
        "",
        f"All notable changes to **{name}** are documented in this file.",
        "",
        "The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), "
        "and this project adheres to [Semantic Versioning](https://semver.org/).",
        "",
        f"## [v0.1.0] - {today}",
        "",
        "### Added",
        f"- Initialized **{name}** from `m5stack-stopwatch-template` (`{revision}`).",
        "- Default `LICENSE` is MIT; replace `LICENSE` and state the chosen license if distributing under different terms.",
        "",
    ])
    (checkout / "CHANGELOG.md").write_text(contents, encoding="utf-8", newline="\n")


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


def verify_lvgl_replay(pio, capture_dir=None):
    run([pio, "run", "-e", "native-lvgl"])
    program = "program.exe" if os.name == "nt" else "program"
    executable = build_folder() / "native-lvgl" / program
    if capture_dir is not None:
        target = Path(capture_dir).expanduser().resolve()
        target.mkdir(parents=True, exist_ok=True)
        run([sys.executable, "tools/lvgl_replay.py", executable, target])
        return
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


def verify(native_only, modules, capture_dir=None):
    check(ROOT)
    pio = shutil.which("pio") or shutil.which("platformio")
    if not pio:
        raise ValueError("Install PlatformIO Core and put pio on PATH.")
    checks = [
        ("security audit", partial(run, [sys.executable, "tools/security_audit.py"])),
        ("verification workflow", partial(run, [sys.executable, "-B", "-m", "unittest", "discover", "-s", HOST_TESTS])),
        ("native timer tests", partial(run, [pio, "test", "-e", "native"])),
        ("native console demo", partial(run, [pio, "run", "-e", "native", "-t", "exec"])),
    ]
    if "lvgl" in modules:
        checks.append(("LVGL replay", partial(verify_lvgl_replay, pio, capture_dir)))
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


def _probe_command(command):
    try:
        proc = subprocess.run(command, cwd=ROOT, capture_output=True, text=True, timeout=10, check=True)
        return proc.stdout.strip().splitlines()[0] if proc.stdout.strip() else "ok"
    except (OSError, subprocess.SubprocessError):
        return None


def doctor_report(root=ROOT):
    root = Path(root).resolve()
    layout_ok = True
    layout_error = None
    state = None
    try:
        state = check(root)
    except (OSError, ValueError) as error:
        layout_ok = False
        layout_error = str(error)

    security_audit = importlib.import_module("security_audit")
    findings = security_audit.scan_repo(root)

    hooks_path = None
    if (root / ".git").exists():
        try:
            hooks_path = subprocess.check_output(
                ["git", "config", "--local", "--get", "core.hooksPath"],
                cwd=root, text=True, stderr=subprocess.DEVNULL,
            ).strip()
        except subprocess.SubprocessError:
            hooks_path = None

    browser = None
    try:
        check_owner_card_mod = importlib.import_module("check_owner_card")
        browser = check_owner_card_mod.browser_path()
    except (ImportError, OSError, ValueError):
        browser = None

    pio = shutil.which("pio") or shutil.which("platformio")
    gxx = shutil.which("g++")
    pkg_config = shutil.which("pkg-config")
    sdl2_version = _probe_command([pkg_config, "--modversion", "sdl2"]) if pkg_config else None
    node = shutil.which("node")

    return {
        "root": str(root),
        "python": sys.version.split()[0],
        "git": _probe_command(["git", "--version"]),
        "hooks_path": hooks_path,
        "push_guard_active": hooks_path == ".githooks",
        "project_status": state,
        "layout_ok": layout_ok,
        "layout_error": layout_error,
        "security_audit_findings": len(findings),
        "toolchains": {
            "pio": pio,
            "g++": gxx,
            "pkg_config": pkg_config,
            "sdl2": sdl2_version,
            "node": node,
            "companion_node_modules": (root / "03. Testing/companion/node_modules").is_dir(),
            "browser": browser,
        },
    }


def print_doctor(report):
    print(f"StopWatch Doctor — {report['root']}")
    print(f"Python: {report['python']} | Git: {report['git'] or 'missing'}")
    hooks_value = report["hooks_path"] or "unset"
    guard_status = "enabled" if report["push_guard_active"] else f"not active ({hooks_value})"
    print(f"Push guard (.githooks): {guard_status}")
    if report["project_status"]:
        st = report["project_status"]
        print(f"Stage: {st['stage']} ({st['kind']}) — {st['focus']}")
    print(f"Layout & skill parity: {'OK' if report['layout_ok'] else 'FAILED: ' + str(report['layout_error'])}")
    print(f"Security audit: {report['security_audit_findings']} finding(s)")
    tools_info = report["toolchains"]
    print("Optional & firmware toolchains:")
    print(f"  pio: {'found' if tools_info['pio'] else 'missing (required for firmware/native C++ builds)'}")
    print(f"  g++: {'found' if tools_info['g++'] else 'missing (required for native tests/SDL preview)'}")
    print(f"  sdl2 (pkg-config): {tools_info['sdl2'] or 'missing (required for --module lvgl)'}")
    print(f"  node: {'found' if tools_info['node'] else 'missing (required for --module setup browser tests)'}")
    print(f"  companion node_modules: {'installed' if tools_info['companion_node_modules'] else 'not installed (run npm --prefix \"03. Testing/companion\" ci)'}")
    print(f"  Chrome/Edge: {'found' if tools_info['browser'] else 'missing (required for owner card & companion tests)'}")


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
        reset_testing_log(checkout)
        reset_changelog(checkout, name, revision)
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
        testing = (checkout / TESTING_REPORT).read_text(encoding="utf-8")
        if testing.partition(EVIDENCE_LOG_MARKER)[2] != EMPTY_EVIDENCE_LOG:
            raise ValueError("Generated project inherited template entries in the evidence log.")
        changelog = (checkout / "CHANGELOG.md").read_text(encoding="utf-8")
        if "Generation smoke test" not in changelog or revision not in changelog:
            raise ValueError("Generated project did not reset CHANGELOG.md cleanly.")
        if not (checkout / "LICENSE").is_file():
            raise ValueError("Generated project is missing default MIT LICENSE.")
        hooks_path = subprocess.check_output(
            ["git", "config", "--local", "--get", "core.hooksPath"], cwd=checkout, text=True
        ).strip()
        if hooks_path != ".githooks" or not os.access(checkout / ".githooks/pre-push", os.X_OK):
            raise ValueError("Generated project did not enable its main push guard.")
        print("Generated project passed layout, module, bug/evidence log, license, and Git checks.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    commands.add_parser("status", help="Show the current stage and document.")
    commands.add_parser("check", help="Validate status and lifecycle files.")
    doctor = commands.add_parser("doctor", help="Inspect repository health and local toolchains.")
    doctor.add_argument("--json", action="store_true", help="Print doctor output as JSON.")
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
    verification.add_argument(
        "--capture-dir", type=Path, default=None,
        help="Optional directory to save round LVGL replay PNG captures.",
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
        elif args.command == "doctor":
            report = doctor_report(ROOT)
            if args.json:
                print(json.dumps(report, indent=2, ensure_ascii=False))
            else:
                print_doctor(report)
            if not report["layout_ok"] or report["security_audit_findings"] > 0:
                raise ValueError("Doctor found layout or security audit issues.")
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
            verify(args.native_only, set(args.module), args.capture_dir)
        elif args.command == "new":
            new_project(args.name, args.destination)
    except (OSError, ValueError, subprocess.CalledProcessError, zipfile.BadZipFile) as error:
        parser.exit(1, f"Project command failed: {error}\n")


if __name__ == "__main__":
    main()
