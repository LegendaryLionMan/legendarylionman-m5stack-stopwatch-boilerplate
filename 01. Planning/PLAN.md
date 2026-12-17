# Plan and decisions

## Template milestones

| Milestone | Result |
|---|---|
| Discover | Compare all six sibling checkouts and record reusable patterns and gaps. |
| Assemble | Deliver a neutral timer, independently buildable targets, stage documents, an owner quick reference (TPL-003), a project generator, and GitHub CI. |
| Qualify | Run the fresh-copy, host, firmware compile, and real-watch smoke checks. Record flashed revision, panel dimensions, PSRAM, USB, and button behavior. |
| Pilot | Create a throwaway derivative or use the next approved app. Track which files needed edits and which setup steps still required reverse engineering. |
| Extend | Use pilot evidence to decide the first optional module and keep the basic project fast to scaffold and verify. |

For a new app, replace the milestones with small slices that each have an acceptance check. Link work to requirement IDs and put the next slice in `project-status.json`.

## Decisions

| Decision | Rationale and revisit condition |
|---|---|
| One PlatformIO project at the repository root | Existing tooling keeps a familiar invocation. Firmware and native tests sit in their lifecycle folders. |
| Plain C++ timer, simple M5GFX device screen, console demo | A fresh project can compile and exercise the device path without SDL or LVGL. Revisit when a pilot needs repeatable shared UI or native screenshots. |
| Board runtime dimensions drive layout | Vendor specifications and prior simulator layouts differ. Capture the detected size at smoke test and use it for any future simulator baseline. |
| Stage in a small checked manifest | An agent can resume from the same state and see the current focus. Stage marks the current work, and earlier requirements can still change. |
| Project bug logs start empty (TPL-005) | The generator copies the debug workflow and leaves existing findings with their project. Revisit if generated projects need an explicit way to carry forward a known defect. |
| Single local and CI verification entry point | Both callers run the same tests and build. Add device-specific evidence when a device is present. |
| One work branch per change (TPL-006) | Multiple computers can work from the same `main` and hand off a work branch without mixing unrelated changes. A PR brings the checks and diff together. Enable GitHub enforcement when the repository supports it. |
| Round circular RGBA test printscreens (MOD-001) | The C152 panel is physically circular. `tools/lvgl_replay.py` emits 468×468 8-bit RGBA PNGs with transparent corners and a 1 px anti-aliased edge while keeping raw RGB565 hashes exact (`--shape square` available for raw-buffer debugging). |
| Multi-harness tidiness, skill parity & secret audit (TPL-007) | Thin pointers (`CLAUDE.md`, `GEMINI.md`, `.github/copilot-instructions.md`), byte-identical `.agents/skills/` ↔ `.github/skills/`, root allowlist tests, and `tools/security_audit.py` prevent multi-agent clutter and secret/path leaks across harnesses. |
| MIT default license (TPL-001) | Template ships with MIT `LICENSE`; new projects using another license must state that license explicitly and replace `LICENSE` when initialized. |
| Mandatory README banner & visual QA gallery (TPL-008) | `tools/render_branding.py` renders `04. Documentation/header-banner.png` (`2240×720`) from `tools/branding.json` on `new`/`init`, and `tools/qa_capture.py` builds `qa_screenshots/01..06` (using authentic CI LVGL captures for `01..03` via `--lvgl-dir` when available) so visual regressions and stale README badges fail CI. |
| Boilerplate lineage & 3-way manifest upgrades (TPL-009) | `project-status.json` records `boilerplate` metadata alongside `template_revision`; `tools/boilerplate-manifest.json` separates `managed`, `merge`, and `project_owned` paths so `project.py upgrade --apply` patches shared tooling safely on a branch while never touching project firmware or requirements. |
| GitHub topics, Pages, automated release packaging & C152 playbook (TPL-010) | Storing GitHub `description`/`topics`/`homepage` in `tools/branding.json` (`sync-github`) keeps discoverability consistent across forks; `.github/workflows/pages.yml` serves `quick-reference.html` + `companion/index.html` over HTTPS for frictionless Web Serial; `04. Documentation/HARDWARE-PLAYBOOK.md`, `tools/bench_hw.py`, and `tools/release_package.py` capture proven C152 optimizations from sibling apps. |
| Condition-first docs, accessible visuals, offline selector & split advisory checks (TPL-012–014) | Owners and LLMs need unambiguous separation between `setup` (USB only) vs. `setup-ap` (USB + hotspot), `Fresh Install` (erases NVS) vs. verified OTA `update`, and read-only checks vs. remote/device mutations. Placing `firmware-selector.html` under `04. Documentation/` (and staging it in Pages) keeps the repo root spotless while classifying guides/checker as `managed` and selector as `merge`. Separating deterministic blocking checks from non-blocking `--advisory` prose review prevents false CI blocks on technical terms or historical evidence. Revisit if derived apps need custom selector layouts outside `04. Documentation/`. |
| Require every selected feature and preserve both selector URLs (TPL-013–014) | A partial match suggested an incompatible image. The Owner Hub and offline card resolve links from different directories. Stage both from the same source. Revisit if a new build supports touch with setup or an entry point changes. |

## Stage handoffs

- Requirements to Planning when the core flow and acceptance are written.
- Planning to Implementation when the first slice, relevant risks, and test approach are identified.
- Implementation to Testing when the slice builds and reviewers can reproduce it.
- Testing to Documentation when results and remaining physical checks are recorded.
- Documentation to Go-Live when setup, behavior, and known gaps match the build.
- Go-Live to the next cycle after recording the published revision or the decision to keep the build local.
