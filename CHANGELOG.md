# Changelog

All notable changes to **M5Stack StopWatch Template** are documented in this file.

The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and this project adheres to [Semantic Versioning](https://semver.org/).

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
