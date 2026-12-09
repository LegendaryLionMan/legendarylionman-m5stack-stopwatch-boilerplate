# M5Stack StopWatch starter

Start a new app on the M5Stack StopWatch with a working stopwatch core, a minimal device screen, native tests, and a project workflow that carries forward to the next checkout.

[Open the printable HTML quick reference](quick-reference.html) for the starter watch controls and USB startup check.

## Start a project

From a committed copy of this template, run:

```powershell
python tools/project.py new "My Watch" ../m5stack-stopwatch-mywatch
cd ../m5stack-stopwatch-mywatch
python tools/project.py status
```

The command copies tracked files from the template revision, records that revision, resets `project-status.json`, `03. Testing/BUG_REPORT.md`, `03. Testing/TESTING.md`, and `CHANGELOG.md`, and initializes a new Git repository on `main`. The starter firmware is already included. Set the new product's purpose, target hardware, and acceptance criteria in [Requirements](00.%20Requirements/REQUIREMENTS.md). On the source template, `python tools/project.py check-generation` checks a fresh checkout from the current commit.

## Build and test

Install Python 3.10 or later, PlatformIO Core, and a host C++ compiler on PATH. On Windows, the reference host uses MSYS2 UCRT64's `g++`. Run from the repository root.

```powershell
python tools/project.py doctor
python tools/project.py check
python tools/security_audit.py
python tools/project.py verify
```

`doctor` reports local repo health, `.githooks` status, and installed toolchains (`pio`, `g++`, SDL2, `node`, Chrome/Edge). `verify` runs the security audit, host tests, native timer tests, native console demo, and builds the ESP32 firmware. It continues through independent checks and reports any failures at the end. Use `--native-only` for the fast host loop. See [Testing](03.%20Testing/TESTING.md) for physical checks and [Setup and architecture](04.%20Documentation/DEVELOPMENT.md) for flashing and recovery.

Choose an [optional module](02.%20Implementation/MODULES.md) when the new app needs a graphical LVGL/SDL preview, power diagnostics, or an owner setup companion. The default firmware and console demo stay available. Module verification is explicit, for example `python tools/project.py verify --module lvgl` (pass `--capture-dir .tmp/lvgl-shots` to save round `468×468` circular RGBA test printscreens for inspection).

## Project workflow

Start each change on a new branch and merge it into `main` through a GitHub pull request after the checks pass. See the [Git workflow](04.%20Documentation/GIT-WORKFLOW.md) to set up another computer or work on multiple branches in parallel.

| Stage | Working document |
|---|---|
| 00. Requirements | [Product scope and acceptance](00.%20Requirements/REQUIREMENTS.md) |
| 01. Planning | [Plan and decisions](01.%20Planning/PLAN.md), [ideas and experiments](01.%20Planning/IDEAS.md) |
| 02. Implementation | [Firmware and boundaries](02.%20Implementation/README.md) |
| 03. Testing | [Test matrix and evidence](03.%20Testing/TESTING.md), [bug report and debug sessions](03.%20Testing/BUG_REPORT.md) |
| 04. Documentation | [Setup, architecture, and troubleshooting](04.%20Documentation/DEVELOPMENT.md) |
| 05. Go-Live | [GitHub and release checklist](05.%20Go-Live/RELEASE.md) |

Read [AGENTS.md](AGENTS.md), [STRUCTURE-POLICY.md](04.%20Documentation/STRUCTURE-POLICY.md) (`CLAUDE.md`, `GEMINI.md`, and `.github/copilot-instructions.md` point to them), [SECURITY.md](SECURITY.md), and the [skill inventory](04.%20Documentation/SKILLS.md) when handing the project to an agent. See the [project review](01.%20Planning/PROJECT-REVIEW.md) for the evidence behind the starter choices and the [M5Stack ecosystem map](04.%20Documentation/M5STACK-ECOSYSTEM.md) for official tools, community repositories, and telemetry references.

When work changes stages, update the current focus with `python tools/project.py set-stage 01 "Plan the first user flow and its checks"`.

## Versioning

Current template release: [`v1.0.1`](https://github.com/LegendaryLionMan/m5stack-stopwatch-template/releases/tag/v1.0.1) — see [CHANGELOG.md](CHANGELOG.md).

## License

Default template license is [MIT](LICENSE). When creating a new project that uses a different license or third-party notices, state the chosen license explicitly and replace `LICENSE` before distribution.
