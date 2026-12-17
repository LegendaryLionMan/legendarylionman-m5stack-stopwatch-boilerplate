# User Manual — M5Stack StopWatch Boilerplate

This manual explains how to start a new **M5Stack StopWatch C152 (`ESP32-S3R8`)** app from `LegendaryLionMan/legendarylionman-m5stack-stopwatch-boilerplate`, customize the README banner and QA gallery, verify firmware and host tests, keep the project synced with upstream boilerplate releases, and work cleanly across AI coding harnesses.

---

## 1. Creating a New StopWatch App

### Option A — GitHub "Use this template" + `project.py init` (Recommended)

1. Click **Use this template → Create a new repository** on [legendarylionman-m5stack-stopwatch-boilerplate](https://github.com/LegendaryLionMan/legendarylionman-m5stack-stopwatch-boilerplate), or run:
   ```powershell
   gh repo create my-watch-app --template LegendaryLionMan/legendarylionman-m5stack-stopwatch-boilerplate --public --clone
   cd my-watch-app
   ```
2. Initialize the repository in place:
   ```powershell
   python tools/project.py init "My Watch App"
   ```
   This writes your `project-status.json` (Stage `00` + `boilerplate` lineage), clears `03. Testing/BUG_REPORT.md` and `03. Testing/TESTING.md` project logs, resets `CHANGELOG.md` to `v0.1.0`, customizes `tools/branding.json` + `README.md` (`v0.1.0`), re-renders `04. Documentation/header-banner.png`, and activates `.githooks/pre-push`.

### Option B — Local Clone + `project.py new`

From a committed copy of this boilerplate:

```powershell
python tools/project.py new "My Watch App" ../m5stack-stopwatch-mywatch
cd ../m5stack-stopwatch-mywatch
python tools/project.py status
```

Pass `--skip-banner` to `init` or `new` if you intentionally want to re-render `04. Documentation/header-banner.png` later.

> **Default License**: New projects ship with the [MIT License](../LICENSE). If your app uses a different license or third-party notices, explicitly state the license choice and replace `LICENSE` at creation.

---

## 2. Customizing Your Banner, GitHub Topics & Visual QA Gallery

Every StopWatch repository opens its `README.md` with `04. Documentation/header-banner.png` (`2240×720`, `1120×360 @ 2x`) and includes a 6-shot `qa_screenshots/` gallery.

1. Edit [`tools/branding.json`](../tools/branding.json) to adjust the eyebrow, title (`title_white` + `title_gold`), subtitle, description, 4 pill badges, dial readout (or optional `"dial_image": "qa_screenshots/01_..."` to embed a real `468×468` render), and `github` metadata (`description`, `topics`, `homepage`). Keep release versions managed automatically by `auto-release.yml` on PR merge.
2. Re-render the hero banner or optional OpenGraph preview (writes local images only):
   ```powershell
   python tools/render_branding.py
   python tools/render_branding.py --social-preview .tmp/social-preview.png
   ```
3. Preview, then optionally sync your repository's GitHub **About** description, topics, homepage, merge hygiene, and branch protection (remote mutation):
   ```powershell
   python tools/project.py sync-github --dry-run --protect-main
   python tools/project.py sync-github --protect-main
   ```
4. Capture or refresh the 6 visual QA screenshots (`01_watch_idle.png`–`03_watch_paused.png` round `468×468` RGBA with transparent corners, `04_quick_reference.png`, `05_companion_mobile.png`, `06_companion_desktop.png`):
   ```powershell
   # Preserve authentic LVGL 01..03 dial renders while updating 04..06:
   python tools/qa_capture.py --skip-dials
   # Or import fresh SDL/LVGL 9.6 replay captures (e.g. from CI artifact lvgl-captures):
   python tools/qa_capture.py --lvgl-dir path/to/lvgl-captures
   ```
5. Optional **GitHub Pages** Owner Hub: `.github/workflows/pages.yml` publishes `quick-reference.html`, `companion/index.html`, and `04. Documentation/firmware-selector.html` over HTTPS so owners can compare profiles and connect via Web Serial without cloning.

See [HARDWARE-PLAYBOOK.md](HARDWARE-PLAYBOOK.md) for harvested C152 firmware, LVGL 9.6, audio, power, and NVS Safe Mode engineering rules, plus `tools/bench_hw.py`, `tools/flash_update.py`, and `tools/release_package.py`.

---

## 3. Daily Development, Modules & Verification

### Read-Only Local Checks (Never Contact Watch or GitHub)

```powershell
python tools/project.py status --offline
python tools/project.py doctor --offline
python tools/project.py check
python tools/check_documentation.py
python tools/check_documentation.py --advisory
python tools/security_audit.py
python tools/security_gate.py --profile stopwatch --offline --fail-on high
python -B -m unittest discover -s "03. Testing/host"
python tools/check_owner_card.py
node --test "03. Testing/companion/companion.test.cjs"
```

### Offline Native & Firmware Builds (Requires PlatformIO Core + `g++`)

```powershell
python tools/project.py verify --native-only
python tools/project.py verify
python tools/project.py verify --module lvgl --capture-dir .tmp/lvgl-captures
```

### Firmware Choice, Fresh Install vs. Data-Preserving Update

- Open [firmware-selector.html](firmware-selector.html) offline to compare profiles without touching any watch or opening Web Serial (`setup` provides USB setup only; `setup-ap` adds the Watch Hotspot at `192.168.4.1`).
- **Fresh Install (`*-merged.bin` or Web Flasher):** Overwrites saved NVS (`0x9000–0xDFFF`, erasing saved brightness).
- **Update (`tools/flash_update.py`):** Preserves NVS only when installed firmware answers `SW1 hello`, requested image is `*-firmware.bin`, `release-metadata.json` matches, and active OTA `otadata` is valid. Note that `--dry-run` still contacts the watch over USB serial/`esptool read_flash` without writing flash; stop if any check fails.

When moving between lifecycle stages (`00`–`05`), update `project-status.json`:

```powershell
python tools/project.py set-stage 02 "Implement watch dial and button handlers"
```

---

## 4. Tracking & Applying Boilerplate Upgrades

In any derived project (or adopted pre-boilerplate repo), check for upstream updates at any time:

```powershell
# Compare recorded boilerplate version vs latest upstream release
python tools/project.py version

# Read CHANGELOG release & upgrade notes between your version and latest
python tools/project.py upgrade --check

# Preview classified file changes (managed / merge / project_owned)
python tools/project.py upgrade --plan

# Audit every public m5stack-stopwatch-* sibling repo in your GitHub account
python tools/project.py fleet --markdown

# Apply managed + merge updates on a fresh branch using 3-way merge
python tools/project.py upgrade --apply
```

Derived projects that replace the starter firmware or keep legacy folder layouts can declare `"verification"`, `"quick_reference"`, `"companion_index"`, `"header_banner"`, `"qa_gallery_mode"`, `"extra_allowed_root_dirs"`, and `"extra_allowed_root_files"` in `project-status.json` so `tools/project.py check`, `verify`, and `test_hygiene.py` work without forking managed files.

Before starting an LLM session or flashing shared C152 hardware, check and acquire the multi-LLM blocker (`python tools/project.py lock --owner "<agent>" --note "..." [--hardware] [--github]`), and release it with `python tools/project.py unlock`. To feed reusable C152 or tooling learnings back to the boilerplate, follow [`boilerplate-contribute`](../.agents/skills/boilerplate-contribute/SKILL.md).

See [BOILERPLATE-UPGRADES.md](BOILERPLATE-UPGRADES.md) for the full contract and `04. Documentation/PROJECTS.md` on the upstream boilerplate for the public project registry.

---

## 5. Working Across Multiple AI Harnesses

This repository maintains a single canonical rulebook in [`AGENTS.md`](../AGENTS.md) and [`STRUCTURE-POLICY.md`](STRUCTURE-POLICY.md):
- `CLAUDE.md`, `GEMINI.md`, and `.github/copilot-instructions.md` stay thin pointers to `AGENTS.md`.
- `.agents/skills/` and `.github/skills/` stay byte-for-byte identical (verified by `project.py check` and `test_hygiene.py`).
- Start every change on a branch from `origin/main` (enforced locally by `.githooks/pre-push`) and merge through a pull request with green `merge-ready` CI.

## Reading the screen map

Match the numbers on the main display to the numbered descriptions. Red markers identify actions. Blue markers identify readings.
On a phone, scroll below the dial for the full list. The README also has an expandable text guide.
