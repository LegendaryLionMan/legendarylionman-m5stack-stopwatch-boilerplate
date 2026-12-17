# GitHub and release checklist

## 0. One-Time GitHub Setup (`RELEASE_TOKEN` & Security)

- Add the fine-grained personal access token secret **`RELEASE_TOKEN`** (Contents, Pull requests, and Workflows: read and write) in **Settings → Secrets and variables → Actions** (or `gh secret set RELEASE_TOKEN`) so `auto-release.yml` opens `release/vX.Y.Z` pull requests whose checks run automatically. Never paste or ask for the token in chat.
- Enable **Dependabot alerts**, **Dependabot security updates**, **Secret scanning**, **Push protection**, and **CodeQL** across the repo via `python tools/project.py sync-github --enable-discussions --enable-security --protect-main`.

## Repository setup

- [ ] Confirm the Git author, default branch, repository name, owner, and visibility.
- [ ] Review tracked files, local config exclusions, `python tools/security_audit.py` (0 findings), `python tools/security_gate.py --profile stopwatch --offline --fail-on high`, and `.agents/skills/` ↔ `.github/skills/` parity.
- [ ] Confirm the license: default `LICENSE` is MIT; if the project uses another license or third-party notices, explicitly state it and replace `LICENSE` before public distribution.
- [ ] Attach the selected GitHub remote, verify visibility and push targets, and use the [Git workflow](../04.%20Documentation/GIT-WORKFLOW.md). Protect `main` by requiring pull requests and the `merge-ready` check.
- [ ] Open a PR with changes described under `## [Unreleased]` in `CHANGELOG.md` (with `### Upgrade notes for derived projects` on the boilerplate). Do **not** manually bump versions, push tags, or run `gh release create` — `verify.yml` enforces `tools/auto_release.py guard`.

## Release on Merge & Blocking Security Gate

- Every PR merged into `main` triggers `.github/workflows/auto-release.yml` + `tools/auto_release.py` (1–4 PRs → patch, 5+ PRs → minor; major only via manual workflow dispatch `bump: major`), updating `tools/branding.json`, `README.md`, `CHANGELOG.md`, and re-rendering `04. Documentation/header-banner.png` via `tools/release.json`.
- Merged release PRs tag `vX.Y.Z` on the release merge commit and dispatch `.github/workflows/release.yml` (`verify-tag` → pinned `security-gate` → `package-firmware` + `firmware_budget.py --require-complete` → `publish`), attaching firmware `.bin` assets, `release-metadata.json`, `SHA256SUMS.txt`, `SECURITY-REPORT-<tag>.md`, CycloneDX SBOM (`sbom-<tag>.cdx.json`), and SLSA provenance (`actions/attest-build-provenance`), then triggering `pages.yml` for the GitHub Pages Owner Hub & Web Flasher.

## Firmware distribution

- [ ] Record the commit, PlatformIO environment, board revisions tested, and verification results.
- [ ] Confirm cold boot, input, upload recovery, and any power or data migration behavior required for this release.
- [ ] Verify the HTML quick reference matches the shipped controls, firmware capabilities, and setup instructions (`TPL-003`).
- [ ] Verify packaged owner artwork (`header-banner.png`, `qa_screenshots/*.png`) belongs to this product and its labels match the current controls (`python tools/qa_capture.py --skip-dials` preserves authentic LVGL `01..03` dial renders).
- [ ] For any optional profile in the release, log its source and dependency versions, the fresh-project build, relevant browser or fixture results, and physical acceptance evidence. Mark profiles with outstanding physical checks as pending.
- [ ] Document install and rollback steps clearly: browser flashing (`*-merged.bin` from `0x0000`) is a **Fresh Install** that overwrites saved NVS settings (`0x9000–0xDFFF`); data-preserving updates use the verified CLI OTA updater (`python tools/flash_update.py --port <PORT> --package <app.bin> --metadata release-metadata.json --profile <profile>`).
- [ ] Sync GitHub metadata (`python tools/project.py sync-github --protect-main --enable-discussions --enable-security`) from `tools/branding.json` and enable GitHub Pages if shipping the Owner Hub.

Release creation, checksums, SBOMs, and provenance attestations are automated on merge; never manually push version bumps or tags inside pull requests.
