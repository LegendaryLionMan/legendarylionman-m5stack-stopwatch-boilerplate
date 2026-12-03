"""Local project status, verification, and template generation."""

import argparse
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

ROOT = Path(__file__).resolve().parents[1]
STATUS_FILE = "project-status.json"
STAGES = {
    "00": "00. Requirements/REQUIREMENTS.md",
    "01": "01. Planning/PLAN.md",
    "02": "02. Implementation/README.md",
    "03": "03. Testing/TESTING.md",
    "04": "04. Documentation/DEVELOPMENT.md",
    "05": "05. Go-Live/RELEASE.md",
}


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
        "AGENTS.md",
        "platformio.ini",
        ".agents/skills/stopwatch-project/SKILL.md",
        ".github/workflows/verify.yml",
        *STAGES.values(),
    )
    missing = [item for item in required if not (root / item).is_file()]
    if missing:
        raise ValueError("Missing project files: " + ", ".join(missing))
    return state


def show_status(state):
    document = STAGES[state["stage"]]
    print(state["name"])
    print(f"Stage: {document.split('/')[0]}")
    print(f"Focus: {state['focus']}")
    print(f"Read: {document}")
    if "template_revision" in state:
        print(f"Template revision: {state['template_revision']}")


def verify(native_only):
    check(ROOT)
    pio = shutil.which("pio") or shutil.which("platformio")
    if not pio:
        raise ValueError("Install PlatformIO Core and put pio on PATH.")
    commands = [
        ("test", "-e", "native"),
        ("run", "-e", "native", "-t", "exec"),
    ]
    if not native_only:
        commands.append(("run", "-e", "m5stack-stopwatch"))
    for command in commands:
        print("Running pio " + " ".join(command), flush=True)
        subprocess.run([pio, *command], cwd=ROOT, check=True)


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
        check(checkout)
        subprocess.run(["git", "init", "-b", "main"], cwd=checkout, check=True)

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


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    commands.add_parser("status", help="Show the current stage and document.")
    commands.add_parser("check", help="Validate status and lifecycle files.")
    stage = commands.add_parser("set-stage", help="Record a stage and its current focus.")
    stage.add_argument("stage", choices=STAGES)
    stage.add_argument("focus")
    verification = commands.add_parser("verify", help="Run native and firmware checks.")
    verification.add_argument("--native-only", action="store_true")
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
        elif args.command == "set-stage":
            if not args.focus.strip():
                raise ValueError("Describe the focus of the stage.")
            state = check(ROOT)
            state.update(stage=args.stage, focus=args.focus.strip())
            write_status(ROOT, state)
            show_status(state)
        elif args.command == "verify":
            verify(args.native_only)
        elif args.command == "new":
            new_project(args.name, args.destination)
    except (OSError, ValueError, subprocess.CalledProcessError, zipfile.BadZipFile) as error:
        parser.exit(1, f"Project command failed: {error}\n")


if __name__ == "__main__":
    main()
