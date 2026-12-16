# GitHub and release checklist

## 0. One-Time GitHub Setup (`RELEASE_TOKEN` & Security)

- Add the fine-grained personal access token secret **`RELEASE_TOKEN`** (Contents, Pull requests, and Workflows: read and write) in **Settings → Secrets and variables → Actions** (or `gh secret set RELEASE_TOKEN`) so `auto-release.yml` opens `release/vX.Y.Z` pull requests whose checks run automatically. Never paste or ask for the token in chat.
- Enable **Dependabot alerts**, **Dependabot security updates**, **Secret scanning**, **Push protection**, and **CodeQL** across the repo via `python tools/project.py sync-github --enable-discussions --enable-security --protect-main`.

## Repository setup

- [ ] Confirm the Git author, default branch, repository name, owner, and visibility.
- [ ] Review tracked files, local config exclusions, `python tools/security_audit.py` (0 findings), `python tools/security_gate.py --profile stopwatch --offline --fail-on high`, and `.agents/skills/` ↔ `.github/skills/` parity.
- [ ] Confirm the license: default `LICENSE` is MIT; if the project uses another license or third-party notices, explicitly state it and replace `LICENSE` before public distribution.
- [ ] Attach the selected GitHub remote, verify visibility and push targets, and use the [Git workflow](../04.%20Documentation/GIT-WORKFLOW.md). Protect `main` by requiring pull requests and the `merge-ready` check.
- [ ] Open a PR with changes described under `## [Unreleased]` in `CHANGELOG.md` (do **not** manually bump versions — `verify.yml` enforces `tools/auto_release.py guard`).

## Release on Merge & Blocking Security Gate

- Every PR merged into `main` triggers `.github/workflows/auto-release.yml` + `tools/auto_release.py` (1–4 PRs → patch, 5+ PRs → minor; major only via manual dispatch `bump: major`), updating `tools/branding.json`, `README.md`, `CHANGELOG.md`, and re-rendering `04. Documentation/header-banner.png` via `tools/release.json`.
- Merged release PRs tag `vX.Y.Z` and dispatch `.github/workflows/release.yml` (`verify-tag` → blocking `security-gate` → `package-firmware` + `firmware_budget.py` → `publish`), attaching firmware assets, `SECURITY-REPORT-<tag>.md`, CycloneDX SBOM (`sbom-<tag>.cdx.json`), and SLSA provenance (`actions/attest-build-provenance`), then triggering `pages.yml` for the GitHub Pages Web Flasher.

## Firmware distribution

- [ ] Record the commit, PlatformIO environment, board revisions tested, and verification results.
- [ ] Confirm cold boot, input, upload recovery, and any power or data migration behavior required for this release.
- [ ] Verify the HTML quick reference matches the shipped controls, firmware capabilities, and setup instructions (TPL-003).
- [ ] Verify packaged owner artwork belongs to this product and its labels match the current controls. Review an offline print from the release checkout.
- [ ] For any optional profile in the release, log its source and dependency versions, the fresh-project build, relevant browser or fixture results, and physical acceptance evidence. Mark profiles with outstanding physical checks as pending.
- [ ] Choose and record the SemVer version (`vX.Y.Z`, defaulting to `+1` patch unless a minor/major jump is chosen), sync `tools/branding.json` + regenerate `04. Documentation/header-banner.png` (`python tools/render_branding.py`), refresh `qa_screenshots/` (`python tools/qa_capture.py`, replacing `01..03` with authentic LVGL captures via `--lvgl-dir` when available), update `README.md` release badge/link, and update [`CHANGELOG.md`](../CHANGELOG.md) (including `### Upgrade notes for derived projects` on the boilerplate).
- [ ] Describe install and rollback steps, including partition or persisted-data implications if relevant.
- [ ] Sync GitHub metadata (`python tools/project.py sync-github --protect-main --enable-discussions --enable-codeql`) from `tools/branding.json`, enable GitHub Pages (if shipping a web companion), and optionally upload `.tmp/social-preview.png` (`python tools/render_branding.py --social-preview .tmp/social-preview.png`) in GitHub Repository Settings.
- [ ] Prepare merged flashable firmware artifacts + `SHA256SUMS.txt` (`python tools/release_package.py --version vX.Y.Z --all` or via `.github/workflows/release.yml` on `v*` tag push) and record checksums and any flashing offsets required by the chosen method.
- [ ] Push `main` and annotated tag `git tag -a vX.Y.Z -m "Release vX.Y.Z"`, publish via `gh release create vX.Y.Z` (attaching verified firmware artifacts if applicable), and record the tag, release URL, and artifact names.

The GitHub workflow runs on pull requests to `main` and on updates to `main`. Release packaging and publishing are separate tasks.
