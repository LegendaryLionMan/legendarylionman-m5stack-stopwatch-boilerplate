# Requirements

## Product brief

This template provides a starting point for apps on the M5Stack StopWatch C152. Its first user flow proves that the watch can boot, display an elapsed time, and respond to its two programmable buttons. A new project should replace this brief with its purpose, intended user, device revision, smallest useful feature, and explicit exclusions. Keep the starter checks that still apply.

| ID | Requirement | Acceptance |
|---|---|---|
| SW-001 | Boot to a legible elapsed-time display on the StopWatch. | Cold boot shows `00:00.0` and reports panel size and PSRAM over USB. The display is legible inside the circular area. |
| SW-002 | Start or pause with button A. | Repeated presses toggle once per press. The elapsed value holds while paused and resumes from its previous value. |
| SW-003 | Reset elapsed time with button B. | The elapsed value returns to zero. Reset preserves whether the timer was running or paused. |
| SW-004 | Keep elapsed time independent of wall time. | Native coverage exercises pause, resume, reset, rollover and accumulation beyond 32 bits. Firmware uses a monotonic millisecond tick. |
| TPL-001 | Generate a standalone project from the committed template. | Generated checkout has starter firmware, stage files, default MIT `LICENSE` (state and replace if another license is chosen), clean evidence/bug/changelog logs, a new Git repository, and the source revision recorded in its status. |
| TPL-002 | Verify the portable core and compile firmware with one command. | Local verification and pre-merge CI use the same entry point. A failed check reports a failure and independent selected checks still run. Physical evidence is recorded in the test matrix. |
| TPL-003 | Ship a printable owner quick reference with each new project. | The root HTML card opens offline and matches the starter controls and USB diagnostics. |
| TPL-004 | Keep optional modules buildable from a generated project. | Carry source, dependencies, owner instructions, and checks for each listed profile. The default build keeps the original timer behavior. |
| TPL-005 | Give each project a reusable bug report and debug-session history. | The report is linked from project instructions. A generated project inherits the workflow and starts with an empty log. |
| TPL-006 | Make changes on separate branches and integrate them through GitHub pull requests. | A new checkout can use the local `main` push guard. Generated projects enable it. PRs report one check covering core and module verification. Require the check and the PR in GitHub where the repository supports protection. |
| TPL-007 | Enforce multi-harness governance, root tidiness, skill parity, and secret/path safety. | Thin pointers (`CLAUDE.md`, `GEMINI.md`, `.github/copilot-instructions.md`) reference `AGENTS.md` and `STRUCTURE-POLICY.md`; `.agents/skills/` and `.github/skills/` remain byte-identical; `tools/project.py doctor` and `tools/security_audit.py` pass with 0 secrets or hardcoded personal/local paths. |
| TPL-008 | Ship a mandatory README header banner and 6-shot visual QA gallery. | `tools/render_branding.py` renders `04. Documentation/header-banner.png` (`2240×720`, `1120×360 @ 2x`) from `tools/branding.json` automatically on `new` and `init` (opt-out with `--skip-banner`). `tools/qa_capture.py` generates `qa_screenshots/01..06` (with `01..03` as `468×468` RGBA with transparent corners), asserts 0 console errors, 0 px overflow, and ≥44×44 px tap targets, and `test_hygiene.py` enforces version parity across `branding.json`, `README.md`, and `CHANGELOG.md`. |
| TPL-009 | Track boilerplate lineage, public registry, and manifest-driven upgrades. | `project.py new`/`init` and `adopt` record a `boilerplate` object in `project-status.json`; `project.py version` compares recorded vs latest release; `upgrade --check/--plan/--apply` diffs `tools/boilerplate-manifest.json` categories cleanly on a branch via 3-way merge without touching `project_owned` files; `04. Documentation/PROJECTS.md` lists only public `m5stack-stopwatch-*` repos (private repos only with opt-in). |
| SW-005 | Report C152 bring-up stages over USB. | A cold boot distinguishes bus or expander failure, board or panel failure, and successful software startup with geometry and PSRAM. Check the actual screen separately. |
| MOD-001 | Provide an opt-in shared graphical timer on the host and C152. | Mouse/touch and A/B use the same timer actions. Native scenarios replay deterministically and export round 468×468 circular RGBA PNG printscreens matching the circular C152 glass. Fresh C152 evidence is required for hardware readiness. |
| MOD-002 | Report power with explicit units and availability. | The power profile reports battery percentage and millivolts, USB VBUS millivolts, charge state and free memory. Compare USB and battery behavior from a generated build. |
| MOD-003 | Offer opt-in owner setup and status in the browser. | A matching build can read status and persist a validated brightness change over USB. The hotspot profile serves the same page when enabled on the watch. A short B press resets the timer and a hold toggles the hotspot. If the watch rejects a previously accepted setup key, the page clears live readings, disables saving, and allows reconnection. Fresh device and transport evidence is required for hardware readiness. |

## Product decisions for a new app

- List each required peripheral, input gesture, offline behavior, and data source. Mark optional features explicitly.
- Define budgets for interaction latency, memory, and battery life where they affect acceptance. Record the measurement setup beside each budget.
- For saved data, identify what persists, how upgrades are handled, and how recovery is verified. For a companion or network integration, identify where secrets live and what a disconnected user sees.
