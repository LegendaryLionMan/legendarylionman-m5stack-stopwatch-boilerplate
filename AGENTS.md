# M5Stack StopWatch project instructions

- Start with `python tools/project.py status` and read the requirements, the current stage document, and the latest verification evidence. Keep `project-status.json` current as the focus changes.
- For a debug session, read [BUG_REPORT.md](03.%20Testing/BUG_REPORT.md) first. Update existing findings by ID, record the evidence and revision, and leave a session handoff there.
- Update requirements when user-visible behavior changes. Give each accepted requirement a stable ID and refer to that ID in the plan, tests, and PR. Record consequential choices in the plan with the reason and the evidence that would reopen them.
- Use [stopwatch-project](.agents/skills/stopwatch-project/SKILL.md) for kickoff, stage handoff, test evidence, and release preparation. The [skill inventory](04.%20Documentation/SKILLS.md) routes quick-reference, display bring-up, and power telemetry work. Update the relevant skill for reusable workflow changes and keep product-specific facts in their stage documents.
- Keep portable app logic free of Arduino, M5Unified, and preview dependencies. Make board changes in the device adapter. Read the hardware notes before changing bring-up, display, USB, sleep, or input.
- Run `python tools/project.py verify --native-only` for changes to shared logic. Include `python tools/project.py verify` before a firmware handoff. Log date, tested revision, target, command and result. Record flash, USB, touch, battery and peripheral evidence only when observed on the relevant physical setup.
- Keep local configuration, secrets, runtime dumps, and generated builds out of Git. Inspect the diff and Git status before handoff. Follow the release checklist when requested to prepare a remote or publish a build.
