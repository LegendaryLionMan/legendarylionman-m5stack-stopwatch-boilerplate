---
name: stopwatch-project
description: Kick off or debug an M5Stack StopWatch app, move it between lifecycle stages, record verification evidence, or prepare its firmware for GitHub and release.
---

# StopWatch project workflow

1. Run `python tools/project.py status` and `python tools/project.py doctor` at the repository root. Read [requirements](../../../00.%20Requirements/REQUIREMENTS.md) and the stage document shown by the command. For a new product, record its target hardware, smallest testable user flow, peripherals, and what is still undecided. Default `LICENSE` is MIT; if the project uses another license, state it explicitly and replace `LICENSE` at creation.
   Before changing files, start a work branch from the latest `origin/main`. Follow the [Git workflow](../../../04.%20Documentation/GIT-WORKFLOW.md) and [structure policy](../../../04.%20Documentation/STRUCTURE-POLICY.md) to keep the root spotless.
2. Use requirement IDs to connect planned work, code changes, and test evidence. Update [the plan](../../../01.%20Planning/PLAN.md) when a decision changes. Keep exploratory product ideas and criteria for promotion in [the ideas backlog](../../../01.%20Planning/IDEAS.md).
3. For firmware work, use [the board notes](../../../04.%20Documentation/DEVELOPMENT.md). Extend the platform adapter for hardware-specific behavior and keep domain logic runnable with injected time or data.
4. Run the matching native and firmware checks plus `python tools/security_audit.py`. Use [the verification matrix](../../../03.%20Testing/TESTING.md) to capture host, compile, flashed-device, and user acceptance evidence. Reproduce peripheral, power, or transport behavior on the setup that will ship.
5. Update the stage and current focus in `project-status.json` when the work moves, and sync `README.md`, `CHANGELOG.md`, and skills (keeping `.agents/skills/` and `.github/skills/` byte-for-byte identical). For GitHub and distribution, use [the release checklist](../../../05.%20Go-Live/RELEASE.md). Update this skill when a repeated project task exposes a gap in the workflow.

For debugging, open [the bug report](../../../03.%20Testing/BUG_REPORT.md) before reproducing a finding. Keep its case and active index in sync, and finish with evidence and the next actionable step.
