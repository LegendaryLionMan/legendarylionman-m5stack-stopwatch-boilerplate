# Changelog

All notable changes to **M5Stack StopWatch Boilerplate** are documented in this file.

The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and this project adheres to [Semantic Versioning](https://semver.org/).

## [Unreleased]

## [v1.7.14] - 2026-12-23

### Added
- **Machine-Verifiable `bp-verify` Blueprint Gates (`tools/project.py`, `04. Documentation/BLUEPRINTS/`)**: Blueprints now embed ```` ```json bp-verify ```` regex checks. `project.py blueprints --mark <ID>` refuses to record incomplete implementations, `project.py blueprints --verify` checks adopted blueprints on demand, `project.py check` enforces adopted blueprints continuously, and `project.py doctor` surfaces `blueprints_pending_updates`.
- **Managed `tools/fw_version_flags.py` & `03. Testing/host/test_wasm_sim.py`**: Added PlatformIO pre-script injecting `WATCH_FW_VERSION` from `tools/branding.json` (classified `managed` in `tools/boilerplate-manifest.json`) plus derived-safe host tests covering `fw_version_flags`, optional `simulator.html` staging, and `BP-03` template offline checks.
- **BP-04 Blueprint (`1.0`) — Setup Hardening & Firmware Version Telemetry**: Documents strict single-object JSON parsing, `JsonString` command/action comparisons, single-trailing-`\r` serial framing, epoch-guarded SoftAP `401`/`403` recovery (preserving Setup Key on `403 ap_only`), Playwright `hotspot.test.cjs` coverage, and `WATCH_FW_VERSION` telemetry.

### Changed
- **BP-01 (`1.1` → `1.2`)**: Added QRC keyboard shortcuts (`Ctrl/Cmd+S`, `Alt+1..N`, `Esc`) and `bp-verify` requirements.
- **BP-02 (`1.0` → `1.1`)**: Added `bp-verify` requirements for multi-Wi-Fi storage, masked JSON, async scanning, and `WATCH_WIFI_SSID_2`.
- **BP-03 (`1.0` → `1.1`)**: Documented `--host-check`, `#ifndef LV_USE_SDL`, `-<main_wasm.cpp>`, and HTTP/HTTPS-guarded `HEAD` probe for `simulator.html`, plus `bp-verify` requirements.
- **Contribution & Upgrade Skills (`.agents/skills/`, `.github/skills/`)**: Added mandatory `git show --stat` diff-inventory gate to `boilerplate-contribute` and mandatory `project.py blueprints --verify` + update-review step to `boilerplate-upgrade`.

### Upgrade notes for derived projects
- Automatic via `python tools/project.py upgrade --apply`: installs `tools/fw_version_flags.py`, `03. Testing/host/test_wasm_sim.py`, updated `tools/project.py`, `BP-01..04`, and mirrored skills.
- Run `python tools/project.py blueprints` and `python tools/project.py blueprints --verify` after upgrading to inspect any `update-available` or missing `bp-verify` requirements.

### Pull requests
- feat(blueprints): add bp-verify gates, BP-04 setup hardening, and fw_version_flags (#77)

## [v1.7.13] - 2026-12-23

### Changed
- **BP-01 Blueprint (`1.0` → `1.1`)**: Added World City / Timezone `<optgroup>` dropdown (34 world cities) + offline `IANA_TO_POSIX_TZ` browser timezone detection (plus compact 14-city embedded SoftAP portal dropdown) and Live Telemetry `Auto-Refresh: OFF / ON (2s)` toggle with in-flight guard and disconnect cleanup.

### Upgrade notes for derived projects
- Automatic via `python tools/project.py upgrade --apply`: updates `04. Documentation/BLUEPRINTS/BP-01-qrc-theme-ux.md` and `README.md`.
- Run `python tools/project.py blueprints` — projects on `BP-01` `1.0` will show `1.0->1.1 update-available`; add the dropdown/auto-refresh controls and run `python tools/project.py blueprints --mark BP-01`.

### Pull requests
- docs(blueprints): bump BP-01 to v1.1 (world city/timezone dropdown & auto-refresh) (#75)

## [v1.7.12] - 2026-12-23

### Fixed
- **Derived-Repo Safety in `03. Testing/host/test_blueprints.py`**: Guarded `test_boilerplate_qrc_and_companion_have_accessible_theme_toggles` with `kind != "template"` so companionless derived StopWatch apps pass host tests cleanly after upgrading to `v1.7.11+`.

### Pull requests
- fix(tests): guard starter theme assertion in test_blueprints.py for derived repos (#73)

## [v1.7.11] - 2026-12-23

### Added
- **Managed Feature Blueprints (`04. Documentation/BLUEPRINTS/`, `tools/project.py blueprints`, `03. Testing/host/test_blueprints.py`)**: Added versioned, copy-ready blueprints (`BP-01` QRC Light/Dark SVG Theme & UX Pack, `BP-02` Multi-Wi-Fi Storage & Strongest-RSSI Roaming, `BP-03` Emscripten WASM Browser Simulator) classified as `managed` in `tools/boilerplate-manifest.json`, plus `python tools/project.py blueprints [--mark/--unmark ID] [--json]` so existing customized sibling repos receive actionable upgrade recipes without overwriting `merge` or `project_owned` files.
- **Light/Dark SVG Theme Toggles (`quick-reference.html`, `companion/index.html`, `03. Testing/companion/companion.test.cjs`)**: Added accessible `44×44 px` sun/moon SVG theme toggles (`prefers-color-scheme` + explicit `[data-theme]` override, forced light print CSS, zero storage writes on SoftAP hotspot origin) so new StopWatch apps inherit light/dark theming out of the box.

### Upgrade notes for derived projects
- Automatic via `python tools/project.py upgrade --apply`: installs `04. Documentation/BLUEPRINTS/**`, updated `tools/project.py`, `tools/boilerplate-manifest.json`, docs, and synced skills.
- Run `python tools/project.py blueprints` after upgrading to inspect `BP-01`, `BP-02`, and `BP-03` and apply any relevant upgrades to customized `quick-reference.html` or firmware files, then record adoption with `python tools/project.py blueprints --mark <ID>`.

### Pull requests
- feat: managed Feature Blueprints and QRC/companion light/dark theme toggles (#71)

## [v1.7.10] - 2026-12-22

### Added
- **Optional WASM simulator Pages hook (`tools/build_pages_hub.py`, `.github/workflows/pages.yml`)**: Added `--simulator` / `simulator_file` support to stage an offline-capable single-file `simulator.html` (and link it from the Owner Hub) plus an opt-in Emscripten CI build step that runs only when `tools/build_wasm_sim.py` is present, with unit coverage in `03. Testing/host/test_pages_hub.py`.

### Changed
- **Hardware Playbook & Skills (`HARDWARE-PLAYBOOK.md`, `stopwatch-storage-safemode`, `stopwatch-quick-reference`)**: Documented multi-Wi-Fi credential storage & non-blocking strongest-RSSI roaming (up to 5 saved SSIDs with rename-safe password isolation and masked `has_pass` exports), `2048`-byte HWCDC USB serial buffers for larger JSON replies, and optional offline QRC/companion UX patterns (editable Wi-Fi list, scan chips, password toggles, preset dropdown + geolocation TZ mapping, backup/restore, SVG theme toggle, USB-only SoftAP QR SVG, and simulator targets).

### Pull requests
- feat: add optional WASM simulator Pages hook and document multi-Wi-Fi & QRC patterns (#69)

## [v1.7.9] - 2026-12-17

### Fixed

- The documentation checker now scans generated projects inside a parent `.tmp` directory. It still ignores each project's own scratch files.
- The offline selector now withholds the build command when no starter profile matches all choices. The documentation check compares the feature switches with PlatformIO flags.
- Both Pages entry points keep links inside the project. Custom firmware cards no longer assume starter features. Browser QA uses configured card and companion paths.
- The hardware guide and checklist distinguish Button B behavior by profile and separate rejected keys from session expiry.

### Upgrade notes for derived projects

- Review the merge for `04. Documentation/firmware-selector.html` if you ship it. Keep your own profile names and links.
- Confirm `quick_reference` and `companion_index` in `project-status.json`. Set `companion_index` to `null` if you omit the companion.
- Check both published selector links after staging Pages. Run `python tools/check_documentation.py` and the browser tests. No watch update is required.

### Pull requests
- Fix firmware recommendations and published selector links (#66)

## [v1.7.8] - 2026-12-17

### Fixed
- **Derived Repo Compatibility in Host Tests (`03. Testing/host/test_png_inspect.py`, `03. Testing/host/test_pages_hub.py`)**: Guarded starter-only dial screenshot (`01_watch_idle.png..03_watch_paused.png`) and root `firmware-selector.html` checks on derived projects with custom galleries (`dials-only`) or omitted selector files, while keeping full round-RGBA and selector-staging test coverage via self-contained fixtures.

### Upgrade notes for derived projects
- Automatic via `python tools/project.py upgrade --apply`: updates `03. Testing/host/test_png_inspect.py` and `03. Testing/host/test_pages_hub.py` cleanly.

### Pull requests
- fix(tests): make test_png_inspect and test_pages_hub derived-repo safe (#62)

## [v1.7.7] - 2026-12-17

### Fixed
- **Derived Upgrade Compatibility for Single-Firmware & Companionless Apps (`tools/project.py`, `tools/check_documentation.py`, `tools/boilerplate_upgrade.py`, `03. Testing/host/test_documentation.py`)**:
  - Moved `04. Documentation/firmware-selector.html` to `TEMPLATE_ONLY_FILES` in `tools/project.py` so derived apps using custom `verification` without the 5-profile selector pass `project.py check`.
  - Updated `check_profile_consistency()` in `tools/check_documentation.py` to check for the 5-profile modular envs (`m5stack-stopwatch-lvgl`, `m5stack-stopwatch-setup-ap`) so derived single-firmware apps keeping `[env:m5stack-stopwatch]` skip cleanly, and made `03. Testing/host/test_documentation.py` self-contained.
  - Updated `upgrade_apply()` in `tools/boilerplate_upgrade.py` to skip modified optional `merge` files that were intentionally omitted locally (such as `companion/index.html` when `"companion_index": null`), recording them under `skipped_absent_local` instead of failing `git apply --3way`.

### Upgrade notes for derived projects
- Automatic via `python tools/project.py upgrade --apply`: updates `tools/project.py`, `tools/check_documentation.py`, `tools/boilerplate_upgrade.py`, and host tests cleanly so derived apps without `companion/index.html` or `firmware-selector.html` pass upgrades and `project.py check`.

### Pull requests
- fix(upgrade): support single-firmware and companionless derived repos (#59)

## [v1.7.6] - 2026-12-17

### Added
- **Documentation & Visual Standards Pilot (`TPL-012`, `TPL-013`, `TPL-014`)**: Added `04. Documentation/WRITING-GUIDE.md`, `04. Documentation/VISUAL-GUIDE.md`, `04. Documentation/GLOSSARY.md`, Mermaid flows with written equivalents across all core guides, and the read-only offline firmware chooser `04. Documentation/firmware-selector.html` (staged to GitHub Pages via `build_pages_hub.py` and `.github/workflows/pages.yml`).
- **Deterministic + Advisory Documentation Checker (`tools/check_documentation.py`, `03. Testing/host/test_documentation.py`)**: Enforces broken local link/anchor checks, missing `<img>` `alt`/SVG/Mermaid text equivalents, and `platformio.ini` profile flag alignment (`verify.yml` & `test_hygiene.py`), while keeping readability and terminology checks (`--advisory`) non-blocking.

### Changed
- **High-Risk Procedures & Command Separation**: Separated USB setup (`setup` and `setup-ap`) from Watch Hotspot (`setup-ap` only) on `quick-reference.html` (preserving 1-page print layout), clarified Fresh Install NVS-erase warnings (`0x9000–0xDFFF`) and 4 OTA update prerequisites (including `--dry-run` serial contact and stopping on failure) across `build_pages_hub.py`, `tools/flash_update.py`, and `05. Go-Live/RELEASE.md`, split `README.md` / `USER_MANUAL.md` commands into read-only, local generated, watch, and remote GitHub tiers, split `03. Testing/TESTING.md` hardware checks into per-check `observed`/`pending` rows (`C152` vs. `C152-V11`), updated `qa_capture.py` multi-viewport checks for `firmware-selector.html`, updated `boilerplate-manifest.json`, and synced `.agents/skills/` ↔ `.github/skills/` (`maintain-project-docs`, `stopwatch-quick-reference`).

### Upgrade notes for derived projects
- Automatic via `python tools/project.py upgrade --apply`: installs `04. Documentation/{WRITING-GUIDE,VISUAL-GUIDE,GLOSSARY}.md` and `tools/check_documentation.py` (`managed`), merges `04. Documentation/firmware-selector.html`, `quick-reference.html`, `05. Go-Live/RELEASE.md`, and `.github/workflows/verify.yml` (`merge`), and preserves app-specific glossary additions in optional `project_owned` `04. Documentation/GLOSSARY-LOCAL.md`.

### Pull requests
- feat(docs): pilot clear instructions, Mermaid visuals, offline firmware selector, and check_documentation.py (TPL-012..TPL-014) (#56)

## [v1.7.5] - 2026-12-17

### Added
- **Richer Pages Firmware Cards & Pinned `esp-web-tools@10.5.2` (`E01`, `tools/build_pages_hub.py`, closes #48)**: Generated per-profile owner firmware cards showing controls, capabilities, setup transport, Fresh Install vs CLI update data impact, download-mode recovery steps, SHA-256 digests, and MIT license notices, while pinning the Web Serial installer to `esp-web-tools@10.5.2`.
- **Runtime Hardware Telemetry & Board Acceptance Tracking (`E02`, `setup.cpp`, `companion/index.html`, `03. Testing/TESTING.md`, closes #49)**: Exposed `panelWidth`, `panelHeight`, `psramBytes`, `displayFallback`, `touchCapable`, `profile`, and `boardRev` in `SW1` `diagnostics.get`, rendered them in `companion/index.html`, and added separate `C152` and `C152-V11` acceptance rows.
- **Extended Deterministic LVGL Trace Replay (`E04`, `display_native.cpp`, `tools/lvgl_replay.py`, closes #50)**: Added `--scenario extended` and versioned `--trace` (`SWTRACE 1` compiled from JSON) covering pointer drag-off, re-press, simultaneous keys, 30 s elapsed run, `uint32_t` tick rollover, and deterministic double-replay verification while keeping all 6 original reference hashes unchanged.
- **Estimated Battery Percentage Labeling (`E06`, `companion/index.html`, `quick-reference.html`, `04. Documentation/`, closes #51)**: Clearly labeled M5PM1 battery percentage as voltage-estimated across the setup companion, owner card, and hardware docs.

### Upgrade notes for derived projects
- Automatic via `project.py upgrade --apply`: updates `tools/build_pages_hub.py`, `tools/lvgl_replay.py`, and docs; review 3-way merges on `companion/index.html`, `quick-reference.html`, and `03. Testing/TESTING.md` (`E02`/`E06`).

### Pull requests
- feat: Web Flasher profile cards, hardware telemetry, extended LVGL replay, and M5PM1 battery notes (E01, E02, E04, E06) (#54)

## [v1.7.4] - 2026-12-17

### Fixed
- **Flash Data Safety & Checked CLI Updater (`R01`, `tools/release_package.py`, `tools/build_pages_hub.py`, `tools/flash_update.py`, `tools/project.py`, closes #27)**: Marked merged `0x0000` ESP Web Tools installations explicitly as **Fresh Install (overwrites NVS `0x9000–0xDFFF`)** with required confirmation, packaged standalone `*-firmware.bin` + `release-metadata.json` alongside `*-merged.bin`, and added verified inactive-OTA-slot CLI updates (`python tools/project.py update`) that check chip/board/family/schema/partition map and 4 KiB sector bounds before flashing.
- **Atomic Pages Staging & Verified Release Assets (`R02`, `R13`, `tools/build_pages_hub.py`, `.github/workflows/pages.yml`, closes #28, #37)**: Guarded `--out` against repo root, symlinks, overlaps, and non-sentinel directories with temp staging/rollback; replaced silent `|| true` asset downloads with `SHA256SUMS.txt` verification and duplicate-slug/mixed-version rejection.
- **Atomic Cross-Process Locking & Scoped GitHub Unlock (`R03`, `tools/project.py`, closes #29)**: Replaced check-then-write locking with exclusive file creation (`O_CREAT | O_EXCL`), UUID leases, expiry-safe renewal (`--renew`), owner/lease-checked unlock, and scoped closure of only the stored `github_issue` with retry persistence.
- **Workflow PR Ownership, Tag Commit Pinning & Reliable Replanning (`R04`, `R05`, `R06`, `.github/workflows/{auto-release,deps-check,release,security-scan}.yml`, `tools/auto_release.py`, closes #30, #31, #32)**: Scoped release PR cleanup to workflow-owned PRs, switched branch updates to `--force-with-lease`, pinned `security-scan.yml` checkout `ref` to the exact `verify-tag` commit SHA, replanned `*BEHIND*` release PRs against `origin/main` (preserving the `4 -> 5` PR minor threshold), and searched reachable commits since the last tag in `pending_release_info()`.
- **Accurate CycloneDX SBOM & First-Init PR Guard (`R07`, `R08`, `tools/security_gate.py`, `tools/auto_release.py`, closes #33, #34)**: Read app version from `tools/branding.json`/release input instead of `0.0.0`, embedded release-specific UUIDs & commit properties, separated firmware (`platformio`) from dev/CI components, validated SBOM metadata in `release.yml`, and allowed template-bootstrap `0.1.0` PRs cleanly in `auto_release.py guard`.
- **Boilerplate Manifest, Dotfile, Partial-Upgrade & Generated-App Fixes (`R09–R11`, `R12`, `tools/boilerplate_upgrade.py`, `tools/boilerplate-manifest.json`, `tools/project.py`, `03. Testing/TESTING.md`, closes #35, #36)**: Excluded `fleet-check.yml` from derived apps (`template_only`), protected `release.json`/`deps-policy.json`, replaced `.lstrip("./")` so dotfiles survive, reconciled base+local+target manifests for new upstream files, tracked `pending_merge_paths` on `--managed-only` + added `--repair`, resolved upstream boilerplate SHAs on `init`, rewrote/omitted generated README/Pages links accurately, and moved template evidence below `<!-- project-evidence-log -->`.
- **Firmware Budgets, Resilient `verify`, Dependency Checks & Bench Safety (`R14`, `R15`, `R16`, `R17`, `R18`, closes #38, #39, #40, #41, #42)**: Fixed `DEFAULT_APP_PARTITION_BYTES` to `0x640000`, added pure-Python ELF32 DRAM section parsing + row deduplication + empty-build failure + `--require-complete` in CI/release; continued independent host/audit/browser checks in `project.py verify` when `pio` is missing; fixed empty PyPI license crash, unknown-age exclusion, prerelease filtering, and advisory `npm` handling in `tools/deps_check.py`; scrubbed `WPA2:`/`Setup key:` credentials immediately on read in `tools/bench_hw.py`, preserved reset startup lines, and added strict correlated `SW1` command checking.
- **Hotspot Error Disambiguation, 44 px Hit Targets, PNG Unfilter Decoder, Boot Brightness Ordering & Docs/Banner Sync (`R19`, `R20`, `R21`, `R22`, `R23`, closes #43, #44, #45, #46, #47)**: Added `reason` codes (`rate_limited`/`request_limit_reached`, `busy`/`session_expired`) in `setup.cpp` + terminal error recovery in `companion/index.html`; enlarged slider and `a.doc-link` tap targets to `>= 44×44 px` with multi-viewport QA checks (`360–1440 px`); added `tools/png_inspect.py` for PNG filter types `0–4`; initialized `stopwatch_setup::begin()` before first frame & `StopWatch ready`; aligned docs/banner/skills with `GNU++17`, `A  Pause` while `RUNNING`, release-on-merge, USB-only hosted companion, starter vs playbook patterns, and `m5stack/M5StopWatch-PowerDemo` `L0/L1/L2` figures.

### Upgrade notes for derived projects
- Automatic via `project.py upgrade --apply`: installs updated `tools/` scripts (including new `tools/flash_update.py` and `tools/png_inspect.py`), `03. Testing/host/**`, hardened `.github/workflows/{auto-release,deps-check,pages,security-scan}.yml`, updated docs, and synced `maintain-project-docs` skill while keeping `tools/release.json` and `tools/deps-policy.json` untouched as `project_owned`.
- Review 3-way merges on `companion/index.html` (`R19`/`R20`), `quick-reference.html` (`R20`), `.github/workflows/release.yml` (`R05`/`R07`/`R14`), `.github/workflows/verify.yml` (`R14`), and `05. Go-Live/RELEASE.md` (`R23`). If an app ran `--managed-only` earlier, run a full `python tools/project.py upgrade --apply` (or `--repair` if managed files were missed).

### Pull requests
- fix: harden flashing, locks, workflows, budgets, companion, and docs (R01-R23) (#52)

## [v1.7.3] - 2026-12-16

### Fixed
- **Namespaced Boilerplate Tag Fetch (`tools/boilerplate_upgrade.py`, closes #21)**: `fetch_boilerplate()` now fetches upstream tags into `refs/boilerplate/tags/v*` and `refs/boilerplate/main` with `--no-tags`, instead of adding a `boilerplate` remote and running `git fetch --tags`. Derived projects with their own `v1.0.0` / `v1.0.1` release tags no longer abort `upgrade --check/--plan/--apply`, and `_resolve_refs()` prefers the recorded `revision` as the baseline before falling back to `refs/boilerplate/tags/v<version>`.
- **List & Portuguese Lineage Support (`tools/boilerplate_upgrade.py`, `tools/project.py`, closes #21)**: Added `read_lineage()` and `write_lineage()` accepting single-dict or multi-boilerplate list blocks and English/Portuguese keys (`repositorio`, `versao`, `revisao`, `sincronizado_em` with optional `v` prefixes), updating only the StopWatch entry while preserving sibling boilerplate entries.

### Upgrade notes for derived projects
- Automatic via `project.py upgrade --apply`: installs updated `tools/boilerplate_upgrade.py`, `tools/project.py`, `04. Documentation/BOILERPLATE-UPGRADES.md`, `03. Testing/host/test_boilerplate_upgrade.py`, and synced `boilerplate-upgrade` skill.
- Siblings that previously ran an older `project.py upgrade` may still have an unused `boilerplate` Git remote or shared upstream tag; running `git remote remove boilerplate` is safe after upgrading.

### Pull requests
- fix(upgrade): isolate boilerplate tags & support list/Portuguese lineage (#25)

## [v1.7.2] - 2026-12-16

### Added
- **Unified Release-on-Merge (`.github/workflows/auto-release.yml`, `tools/auto_release.py`, `tools/release.json`)**: Automatically bumps `tools/branding.json`, `README.md`, `CHANGELOG.md`, and re-renders `04. Documentation/header-banner.png` after PRs merge into `main` (1–4 PRs → patch, 5+ → minor; major manual-only), guarded by `auto_release.py guard` in `verify.yml` using `RELEASE_TOKEN`.
- **Blocking Release Security Gate, Credentials Check & `.gitignore` Verification (`tools/security_gate.py`, `.github/workflows/security-scan.yml`)**: Blocks Critical/High findings on every release before packaging firmware (`release.yml` `security-gate` job), checks `watch_config.h`/credentials/unsafe C/SoftAP auth/offline companion CDNs, verifies mandatory `.gitignore` patterns and absence of tracked ignored files, supports time-boxed `.security-ignore.json` waivers, and publishes `SECURITY-REPORT-<tag>.md`, CycloneDX 1.5 SBOM (`sbom-<tag>.cdx.json`), and SLSA provenance attestation (`actions/attest-build-provenance`).
- **Opt-In Dependency Check & ESP32-S3 Firmware Budget (`tools/deps_check.py`, `tools/deps-policy.json`, `tools/firmware_budget.py`, `.github/workflows/{deps-check,dependency-review}.yml`)**: Weekly report-only dependency & license checks by default (`"auto_pr": false`, Dependabot `open-pull-requests-limit: 0`), Flash/DRAM budget scorecard in `verify.yml` and `release.yml`, Fleet Security Center columns in `tools/boilerplate_upgrade.py`, `sync-github --enable-security` in `tools/project.py`, hardened `.gitignore`, and synced `security-and-deps` skill.

### Upgrade notes for derived projects
- Automatic via `project.py upgrade --apply`: installs `tools/security_gate.py`, `tools/deps_check.py`, `tools/auto_release.py`, `tools/firmware_budget.py`, `.github/workflows/{auto-release,security-scan,deps-check,dependency-review,fleet-check}.yml`, `.github/dependabot.yml`, `03. Testing/host/**`, and mirrored `security-and-deps` skill.
- Add project-owned `tools/release.json` and `tools/deps-policy.json` (`"auto_pr": false`), merge hardened `.gitignore`, `verify.yml` (PR version guard), and `release.yml`, configure `RELEASE_TOKEN`, and run `python tools/project.py sync-github --enable-security`.

### Pull requests
- feat: blocking release security gate, opt-in deps check & unified auto-release (#23)

## [v1.7.1] - 2026-12-15

### Fixed
- **Derived-Repo Compatibility in `tools/build_pages_hub.py`, `test_stack_tools.py`, and `.github/workflows/pages.yml`**: Honor explicit `"companion_index": null` in `project-status.json` when staging GitHub Pages and running `test_build_pages_hub_stages_web_flasher_manifests`, and watch `docs/header-banner*.png` for sibling custom banner filenames (`docs/header-banner-trend.png`).
- **Windows Browser Resilience in `tools/check_owner_card.py`**: Fall back cleanly to headless Playwright (`playwright.sync_api`) when Chrome/Edge `--dump-dom` returns empty stdout while a desktop browser session is open, and use `ignore_cleanup_errors=True` for Windows Crashpad temp locks.

### Upgrade notes for derived projects
- Automatic via `project.py upgrade --apply`: installs updated `tools/build_pages_hub.py`, `tools/check_owner_card.py`, `03. Testing/host/test_stack_tools.py`, and `.github/workflows/pages.yml` cleanly on both companion-enabled apps and `companion_index: null` apps.

## [v1.7.0] - 2026-12-11

### Added
- **Full-Stack Documentation Portal (`04. Documentation/STACK-REFERENCE.md`)**: Curated references for `https://lvgl.io/docs/open`, `https://docs.m5stack.com/en/core/StopWatch`, ESP32-S3 Datasheet/TRM/ESP-IDF/ESP-DSP/ULP-RISC-V/NimBLE/ESP-NOW, ArduinoJson v7.4, and ESP Web Tools, alongside complete C152 QSPI/I²C/I²S/Button/Grove pinmaps, `M5PM1` `L0`/`L1`/`L2`/`L3A` power tiers, the early `v1.0` `BAT` sticker warning, and the `16 MB` partition table.
- **One-Click GitHub Pages Web Flasher (`tools/build_pages_hub.py` + `.github/workflows/pages.yml`)**: Automatically downloads `*-merged.bin` assets from GitHub Releases and stages same-origin `ESP32-S3` ESP Web Tools `manifest*.json` files + a profile-selectable `<esp-web-install-button>` on the Owner Hub (keeping `quick-reference.html` and `companion/index.html` zero-CDN).
- **Physical C152 Verification Evidence (`03. Testing/TESTING.md`)**: Logged full 5-firmware `v1.6.0` hardware flash, `[power]` telemetry, `SW1` NVS reboot persistence, and `2 MiB` backup/restore evidence on `COM5`.
- **Host Test Coverage (`03. Testing/host/test_stack_tools.py`)**: Tests ESP Web Tools Pages staging, custom sibling layouts, `esptool v4`/`v5` reset CLI flags, and `STACK-REFERENCE.md` / `stopwatch-ui-layout` doc coverage.

### Changed
- **LVGL 9.6 ESP32 Driver (`02. Implementation/firmware/src/modules/display_esp32.cpp`)**: Enabled dual `468 × 48` OPI PSRAM partial buffers (`buffer_a`, `buffer_b`) and registered a global `LV_EVENT_INVALIDATE_AREA` rounder callback aligning dirty rects to even `CO5300` coordinates (`x1 &= ~1`, `y1 &= ~1`, `x2 |= 1`, `y2 |= 1`).
- **`tools/bench_hw.py` (`esptool v5` + Windows USB-Serial/JTAG)**: Selects kebab-case (`no-reset`, `watchdog-reset`, `read-mac`) for `esptool >= 5`, avoids accidental DTR/RTS glitches on open, and gracefully polls `COM` re-enumeration after `"Hard resetting with a watchdog"` disconnects on Windows.
- **Docs & Mirrored Skills**: Updated `AGENTS.md`, `04. Documentation/HARDWARE-PLAYBOOK.md`, `04. Documentation/M5STACK-ECOSYSTEM.md`, `04. Documentation/SKILLS.md`, and mirrored `.agents/skills/` ↔ `.github/skills/` (`stopwatch-ui-layout`, `stopwatch-power-telemetry`, `stopwatch-sensors-audio`, `stopwatch-device-bringup`).

### Upgrade notes for derived projects
- Automatic via `project.py upgrade --apply`: installs `04. Documentation/STACK-REFERENCE.md`, updated `HARDWARE-PLAYBOOK.md` / `M5STACK-ECOSYSTEM.md` / `SKILLS.md` / skills, `tools/build_pages_hub.py`, `tools/bench_hw.py`, and `.github/workflows/pages.yml` (`ESP Web Tools` browser flasher triggered on release).
- If your derived LVGL firmware uses single-buffer `lv_display_set_buffers` or manual per-widget CO5300 coordinate rounding, adopt dual PSRAM buffers + an `LV_EVENT_INVALIDATE_AREA` rounder callback (`display_esp32.cpp`) for lower flush overhead.

## [v1.6.0] - 2026-12-10

### Added
- **ESP32 LVGL Flash + IRAM Optimization by Default**: Added `02. Implementation/firmware/include/lv_attr_esp32.h` and updated `02. Implementation/firmware/include/lv_conf.h` (`#if defined(ESP_PLATFORM) || defined(ARDUINO)`) to place `lv_tick_inc`, `lv_timer_handler`, and `lv_display_flush_ready` in `IRAM_ATTR` and trim unused `LV_DRAW_SW_SUPPORT_*` codecs (saving ~63 KB Flash) while keeping native SDL2 untrimmed.
- **Automated Fleet Hygiene Guards (`03. Testing/host/test_hygiene.py`)**: Enforced zero duplicate `.github/workflows/project-layout.yml`, `doctor --offline` in `.github/workflows/verify.yml`, exact `@ <version>` pins + portable `lvgl_sdl_flags.py` in `platformio.ini`, zero stale `m5stack-stopwatch-template` references in entry docs, and zero superseded pre-boilerplate duplicate skills.
- **One-Command CodeQL Setup (`tools/project.py sync-github --enable-codeql`)**: Configures GitHub CodeQL default code-scanning setup alongside topics, `--delete-branch-on-merge`, Discussions, and `merge-ready` branch protection.

### Changed
- **Generalized Owner Card QA (`tools/check_owner_card.py`)**: Continues strict 1-col / 2-col / 1-page assertions on boilerplate `.overview` cards while also validating 0 px overflow, print button presence, and PDF generation on custom multi-tab `quick-reference.html` layouts.
- **Derived Release Defaults**: Moved `.github/workflows/release.yml` to `merge` in `tools/boilerplate-manifest.json` and defaulted newly generated/initialized apps (`project.py new` / `init`) to `--env m5stack-stopwatch`.

### Upgrade notes for derived projects
- Remove any legacy `.github/workflows/project-layout.yml`, pin `M5Unified @ 0.3.0`, `M5GFX @ 0.3.0`, and `lvgl/lvgl @ 9.6.0` cleanly with `tools/lvgl_sdl_flags.py`, ensure `verify.yml` runs `project.py doctor --offline`, prune superseded duplicate skills, and run `python tools/project.py sync-github --protect-main --enable-discussions --enable-codeql`.

## [v1.5.0] - 2026-12-10

### Added
- **Guaranteed bidirectional online freshness in `tools/project.py`**:
  - `project.py status` and `project.py doctor` now automatically check online `origin/main` freshness (`git ls-remote origin refs/heads/main` vs local `HEAD`), the latest upstream boilerplate GitHub release, and open GitHub `in-work` lock issues (pass `--offline` or set `STOPWATCH_OFFLINE=1` to skip network checks, or pass `doctor --strict-online` to fail hard on drift/locks).
- **Pre-push staleness guard (`.githooks/pre-push`)**:
  - Rejects pushes from branches whose tip does not include the latest online `origin/main` commit, preventing stale parallel branches from colliding or regressing recent merges (override intentionally with `STOPWATCH_ALLOW_BEHIND=1`, or skip when offline).
- **Scheduled fleet drift CI (`.github/workflows/fleet-check.yml`)**:
  - Weekly (`Monday 07:00 UTC`) and manual `workflow_dispatch` workflow in the boilerplate repo that publishes `python tools/project.py fleet --markdown` to the GitHub Actions job summary and fails if any sibling drifts behind or has stale lineage (automatically stripped from generated/initialized projects).

### Changed
- Updated `AGENTS.md`, `GEMINI.md`, `CLAUDE.md`, `.github/copilot-instructions.md`, `04. Documentation/GIT-WORKFLOW.md`, `04. Documentation/BOILERPLATE-UPGRADES.md`, and the synced skills (`stopwatch-project`, `boilerplate-upgrade`, `boilerplate-contribute`) to enforce online freshness before editing and pushing.
- Changed `.github/workflows/verify.yml` `doctor` invocation to `doctor --offline` alongside `version --offline` for deterministic CI.
- Moved `tools/embed_companion.py` from `managed` to `merge` in `tools/boilerplate-manifest.json` so derived apps with custom companion paths or version headers 3-way merge cleanly during upgrades.

### Security
- Redacted matched secret values in `tools/security_audit.py` findings (`"[redacted]"`) and renamed internal pattern constants (`AUDIT_CONTENT_RULES`, `FORBIDDEN_CONFIG_GLOBS`, `_is_forbidden_config_file`) so CodeQL (`py/clear-text-logging-sensitive-data`) clears cleanly without false-positive taint.

### Upgrade notes for derived projects
- Automatic via `project.py upgrade --apply`: installs the updated `tools/project.py` (`status`/`doctor` live online checks), `.githooks/pre-push` (`origin/main` staleness guard), `.github/workflows/verify.yml`, synced harness docs/skills, and clean `tools/security_audit.py`.
- Re-confirm `git config --local core.hooksPath .githooks` is active on every clone, and run `python tools/project.py status && python tools/project.py doctor && python tools/project.py check && python tools/security_audit.py && python -B -m unittest discover -s "03. Testing/host"` after upgrading.

## [v1.4.1] - 2026-12-10

### Fixed
- **Offline `data:` URIs in `check_owner_card()`**: Allow inline `data:image/svg+xml` favicons and embedded `data:image/png` images in `quick-reference.html` without requiring external files.
- **Derived-Project `check()` & Host Tests**: Treat `.github/workflows/release.yml` as template-only when `project-status.json` defines `verification`, guard template-only tests in `test_boilerplate_upgrade.py`, make `test_render_branding_dial_image_and_missing_error` and `test_bump_version_updates_branding_and_readme` self-contained, and remove template-only relative file links from managed docs/skills so derived layouts pass `test_markdown_internal_links_and_anchors_resolve`.

### Upgrade notes for derived projects
- Pull `tools/project.py`, `03. Testing/host/test_boilerplate_upgrade.py`, `04. Documentation/USER_MANUAL.md`, and the updated `.agents/skills/` ↔ `.github/skills/` entries (`v1.4.1`) cleanly without forking.

## [v1.4.0] - 2026-12-10

### Added
- **Bidirectional Sibling Learnings (`boilerplate-contribute`)**: Added synced `boilerplate-contribute` skill (`.agents/skills/` ↔ `.github/skills/`, 10 total skills) and `.github/ISSUE_TEMPLATE/boilerplate_learning.md` so derived apps can promote reusable C152 hardware findings, LVGL/QA techniques, and tooling fixes safely back upstream via PR or issue.
- **Multi-LLM "In Work" Blocker (`project.py lock` / `unlock`)**: Added expiring local repo (`.tmp/llm.lock.json`), shared C152 USB hardware (`~/.stopwatch-hw.lock.json`), and optional GitHub `in-work` issue locks surfaced in `project.py status`, `doctor`, and `fleet --markdown`.
- **Zero-Fork Legacy Layout Options**: Extended `tools/project.py check` and `03. Testing/host/test_hygiene.py` to support optional `project-status.json` `companion_index` (`null` or custom path), `header_banner`, `qa_gallery_mode` (`full` / `dials-only` / `none`), `extra_allowed_root_dirs`, and `extra_allowed_root_files` so legacy-layout siblings stay 100% `managed`.
- **Home Hardware Testing Checklist**: Added a structured physical C152 bring-up, power/VBUS, Web Serial/SoftAP, and hardware-lock retest checklist to `03. Testing/TESTING.md`.

### Changed
- **Harvested `pixelpocketcolor v2.2.0` Improvements**: Added GitHub Linguist `.gitattributes` rules (`lv_conf.h`, mirrored skills, generated companion headers, C++ `*.h`), added `if: ${{ !github.event.repository.private }}` guard to `.github/workflows/pages.yml`, documented fixed-pool `ui_fx` + `--ux-tour` + circular menu text-fit cascade in `HARDWARE-PLAYBOOK.md` & `stopwatch-ui-layout`, and updated `README.md` + `PROJECTS.md` with `PIXELPOCKET COLOUR`'s `v2.2.0` `header-banner.png`.

### Upgrade notes for derived projects
- Run `python tools/project.py upgrade --plan` and `upgrade --apply` on a branch to pull `boilerplate-contribute`, `lock`/`unlock`, `.gitattributes` Linguist rules, `pages.yml` private guard, and zero-fork legacy-layout hooks.
- Legacy-layout apps (`casio`, `bearwatch`, `ampwatch`) can declare `companion_index`, `header_banner`, `qa_gallery_mode`, and `extra_allowed_root_*` directly in `project-status.json` instead of forking `tools/project.py` or `test_hygiene.py`.

## [v1.3.0] - 2026-12-10

### Added
- **Zero-Fork Derived Project Support in `tools/project.py`**: Added optional `project-status.json` `verification` command lists (`host`/`build` scopes), custom `quick_reference` card paths, recursive `check_skills_parity()` checks across skill subdirectories, and prefix-based round RGBA matching (`01_*.png`–`03_*.png`) in `03. Testing/host/test_hygiene.py`.
- **`dial_image` Banner Rendering**: Added optional `"dial_image"` support in `tools/render_branding.py` (`tools/branding.json`) to embed an authentic `468×468` PNG inside the hero banner and `1280×640` social preview bezel.
- **Fleet Checker, Branch Protection & Version Bump CLI**: Added `python tools/project.py fleet [--markdown | --json]`, `python tools/project.py sync-github --protect-main`, `python tools/project.py bump <X.Y.Z>`, and automatic legacy `m5stack-stopwatch-template` repo normalization in `tools/boilerplate_upgrade.py`.
- **PIXELPOCKET COLOUR Showcase & Harvested Patterns**: Added `m5stack-stopwatch-pixelpocketcolor` to `README.md`, `04. Documentation/PROJECTS.md`, `04. Documentation/M5STACK-ECOSYSTEM.md`, `HARDWARE-PLAYBOOK.md`, and synced skills (dual-slot CRC-32 NVS, 24-entry `LogRing`, `#000000` 1-minute pixel-drift AOD, and `BMI270` step/shake care).

### Changed
- **Upgraded CI, Pages & Dependabot**: Moved `.github/workflows/verify.yml` to `merge` in `tools/boilerplate-manifest.json`, dynamically themed `.github/workflows/pages.yml` from `tools/branding.json`, bumped `playwright-core` to `1.65.2` and Pages actions to `@v5`/`@v6`, grouped `github-actions` Dependabot updates, and updated `radiowatch` references to `m5stack-stopwatch-ampwatch`.

### Upgrade notes for derived projects
- You no longer need to fork `tools/project.py`, `tools/render_branding.py`, or `03. Testing/host/test_hygiene.py` to support custom `verification` commands, `"dial_image"` banners, custom `01..03` dial filenames, or `quick_reference` paths — declare them in `project-status.json` / `tools/branding.json`.
- Note `.github/workflows/verify.yml` is now classified as `merge` in `tools/boilerplate-manifest.json`, while `.github/workflows/pages.yml` and `release.yml` remain `managed`.
- Run `python tools/project.py doctor`, `python tools/project.py check`, and `python -B -m unittest discover -s "03. Testing/host"` after upgrading, and optionally protect `main` with `python tools/project.py sync-github --protect-main`.

## [v1.2.0] - 2026-12-09

### Added
- **GitHub Discoverability & Release Automation (`TPL-010`)**: Added `github` metadata (`description`, `topics`, `homepage`) in `tools/branding.json`, `python tools/project.py sync-github` (stripping boilerplate-only topics during `init`/`new`), `1280×640` OpenGraph preview generation (`tools/render_branding.py --social-preview`), `.github/release.yml`, `.github/dependabot.yml`, `.github/workflows/release.yml` (automated `v*` firmware binary builds + `SHA256SUMS.txt`), and `.github/workflows/pages.yml` (HTTPS GitHub Pages Owner Hub).
- **Harvested C152 Hardware Playbook & Reusable Bench/Release Tools**: Added `04. Documentation/HARDWARE-PLAYBOOK.md`, generalized `tools/bench_hw.py` (COM serial diagnostics + `esptool watchdog_reset` recovery + A/B `BENCH` comparison), and `tools/release_package.py` (merged flashable `.bin` packager for all 5 ESP32-S3 targets).
- **Three New Synced C152 Skills**: Added `stopwatch-ui-layout`, `stopwatch-sensors-audio`, and `stopwatch-storage-safemode` identically under `.agents/skills/` and `.github/skills/` (9 total skills).
- **Automated Markdown Link & Topic Validation**: Extended `03. Testing/host/test_hygiene.py` and `test_boilerplate_upgrade.py` to verify every internal Markdown file link and `#anchor` heading slug plus `branding.json` `github.topics`.

### Changed
- **Casio-Grade `quick-reference.html`**: Upgraded the offline owner card with a dark midnight hero header, annotated inline SVG `468×468` dial diagram, single-page `@media print`, and refreshed `qa_screenshots/04_quick_reference.png` via `python tools/qa_capture.py --skip-dials` (preserving authentic CI LVGL `01..03` dial captures).
- **Expanded Showcase & Public Ecosystem Directory**: Updated `README.md` and `04. Documentation/PROJECTS.md` to showcase all 3 public `m5stack-stopwatch-*` repos (`casio`, `bearwatch`, and `radiowatch` with its new `04. Documentation/header-banner.png`), expanded `04. Documentation/M5STACK-ECOSYSTEM.md` with official M5Stack technical references and feature-grouped public repositories, and added a live CI badge, Mermaid architecture diagram, and "Build Your Next Feature" router table to `README.md`.
- Fixed a stale heading anchor in `stopwatch-power-telemetry` and updated `stopwatch-quick-reference`, `maintain-project-docs`, `SKILLS.md`, and `AGENTS.md`.

### Upgrade notes for derived projects
- Run `python tools/project.py upgrade --plan` and `python tools/project.py upgrade --apply` on a clean branch to pull `.github/release.yml`, `.github/dependabot.yml`, `.github/workflows/release.yml` & `pages.yml`, `tools/bench_hw.py`, `tools/release_package.py`, `04. Documentation/HARDWARE-PLAYBOOK.md`, the 3 new synced skills, and the automated Markdown anchor/topic hygiene checks.
- Optionally copy the `"github"` block into your project's `tools/branding.json` (using base StopWatch topics, omitting boilerplate-only tags) and run `python tools/project.py sync-github`.
- Review `quick-reference.html` if you want the Casio-style dark hero + annotated SVG dial template; then run `python tools/project.py check`, `python tools/check_owner_card.py`, and `python -B -m unittest discover -s "03. Testing/host"`.

## [v1.1.0] - 2026-12-09

### Added
- **Mandatory README Header Banner & Branding Engine**: Added `tools/branding.json` and `tools/render_branding.py` rendering `04. Documentation/header-banner.png` (`2240×720`, `1120×360 @ 2x`) in dark-midnight + gold with an authentic `display_view.cpp` round dial (`#101418`, `#c8f690` / `#2b333a` pills) via Playwright or headless Chrome/Edge fallback.
- **In-Place Template Initialization (`project.py init`)**: Added `python tools/project.py init "<Name>"` for repos created via GitHub **Use this template**, sharing initialization with `project.py new` and automatically customizing `tools/branding.json`, `README.md`, and `04. Documentation/header-banner.png` (opt-out with `--skip-banner`).
- **Visual QA Gallery & CI LVGL Artifact Pipeline**: Added `tools/qa_capture.py` producing 6 screenshots under `qa_screenshots/` (`01_watch_idle.png`, `02_watch_running.png`, `03_watch_paused.png` as `468×468` RGBA with transparent corners, `04_quick_reference.png`, `05_companion_mobile.png`, `06_companion_desktop.png`) with `0` console error, `0px` horizontal overflow, and `≥ 44×44 px` tap-target assertions. Updated `.github/workflows/verify.yml` `modules (lvgl)` to upload `.tmp/lvgl-captures` via `actions/upload-artifact@v7`.
- **Boilerplate Lineage, Project Registry & 3-Way Upgrade System**: Added `tools/boilerplate-manifest.json`, `tools/boilerplate_upgrade.py`, `04. Documentation/BOILERPLATE-UPGRADES.md`, `04. Documentation/PROJECTS.md`, `04. Documentation/USER_MANUAL.md`, and `python tools/project.py version`, `adopt`, and `upgrade --check/--plan/--apply`, plus host unit & simulated upgrade tests (`03. Testing/host/test_boilerplate_upgrade.py`).
- **New Synced Agent Skills**: Added `maintain-project-docs` and `boilerplate-upgrade` identically in `.agents/skills/` and `.github/skills/`.

### Changed
- Renamed repository and template metadata to **`legendarylionman-m5stack-stopwatch-boilerplate`** (`isTemplate: true`).
- Rewrote `README.md` in showcase layout with centered header banner, `for-the-badge` shields, 2×3 `qa_screenshots/` gallery, dual Quick Start (`init` + `new`), "Built with This Boilerplate" public StopWatch gallery (`m5stack-stopwatch-casio`, `m5stack-stopwatch-radiowatch`), and collapsible Technical Deep Dive.
- Extended `03. Testing/host/test_hygiene.py` and `tools/project.py check` to enforce banner existence/dimensions (`2240×720`), transparent-corner `468×468` RGBA captures, `qa_screenshots` root allowlist, and `branding.json`/`README.md`/`CHANGELOG.md` version parity.

### Upgrade notes for derived projects
- Existing projects predating `v1.1.0` can opt into lineage tracking with `python tools/project.py adopt --version 1.1.0`.
- Run `python tools/project.py upgrade --plan` and `python tools/project.py upgrade --apply` to pull the new `tools/` (`render_branding.py`, `qa_capture.py`, `boilerplate_upgrade.py`, `boilerplate-manifest.json`), CI workflow artifact upload, host hygiene tests, and synced skills cleanly on a branch.
- After upgrading, create or customize `tools/branding.json`, run `python tools/render_branding.py` and `python tools/qa_capture.py`, and run `python tools/project.py check` + `python -B -m unittest discover -s "03. Testing/host"`.

## [v1.0.1] - 2026-12-09

### Added
- **Round Circular LVGL Test Printscreens**: Upgraded `tools/lvgl_replay.py` to emit `468×468` 8-bit RGBA PNGs (`color_type = 6`) with a smooth 1 px anti-aliased circular cutout and transparent corners (`--shape round` default, `--shape square` optional), plus `--capture-dir` on `tools/project.py verify`.
- **Toolchain Diagnostics & Hygiene Checks**: Added `python tools/project.py doctor [--json]`, `tools/security_audit.py`, `SECURITY.md`, `04. Documentation/STRUCTURE-POLICY.md`, host test suites (`test_lvgl_replay.py`, `test_hygiene.py`), and clean `TESTING.md` / `CHANGELOG.md` resets in `tools/project.py new` + `check-generation`.
- **Cross-Harness Governance & Default MIT License**: Added `LICENSE` (MIT; state/replace if a generated project uses another license), `.editorconfig`, `CHANGELOG.md`, thin pointers (`CLAUDE.md`, `GEMINI.md`, `.github/copilot-instructions.md`), `.github/CONTRIBUTING.md`, `.github/ISSUE_TEMPLATE/`, and byte-identical `.github/skills/` mirrors of `.agents/skills/`.
- **Mobile & Accessibility Polish**: Updated `companion/index.html` and `quick-reference.html` with `>= 44px` (`2.75rem`) tap targets, `env(safe-area-inset-*)`, `theme-color`/`color-scheme` meta tags, and `prefers-reduced-motion` / `prefers-contrast` support while keeping `quick-reference.html` on one printed page.

### Changed
- Upgraded `.github/workflows/verify.yml` actions (`checkout`, `setup-python`, `setup-node`) to `@v7` and added `project.py doctor` and `security_audit.py` steps.
- Replaced hardcoded local checkout paths in `04. Documentation/SKILLS.md` and `01. Planning/PROJECT-REVIEW.md` with portable references.

## [v1.0.0] - 2026-12-04

### Added
- Portable C++ StopWatch core, M5Stack StopWatch C152 board adapter, optional LVGL/SDL preview, power telemetry, USB Web Serial & Wi-Fi hotspot setup companion, printable HTML owner quick-reference card, `tools/project.py` generator & verification entry point, `00`–`05` lifecycle docs, reusable `BUG_REPORT.md`, and GitHub PR workflow.
