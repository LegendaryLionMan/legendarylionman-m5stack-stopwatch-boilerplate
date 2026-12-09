# GitHub and release checklist

## Repository setup

- [ ] Confirm the Git author, default branch, repository name, owner, and visibility.
- [ ] Review tracked files, local config exclusions, and third-party notices. Choose a license before public distribution.
- [ ] Attach the selected GitHub remote, verify visibility and push targets, and use the [Git workflow](../04.%20Documentation/GIT-WORKFLOW.md). When available, protect `main` by requiring a pull request and the `merge-ready` check.
- [ ] Open a PR with requirement IDs, verification evidence, known gaps, and documentation changes.

## Firmware distribution

- [ ] Record the commit, PlatformIO environment, board revisions tested, and verification results.
- [ ] Confirm cold boot, input, upload recovery, and any power or data migration behavior required for this release.
- [ ] Verify the HTML quick reference matches the shipped controls, firmware capabilities, and setup instructions (TPL-003).
- [ ] Verify packaged owner artwork belongs to this product and its labels match the current controls. Review an offline print from the release checkout.
- [ ] For any optional profile in the release, log its source and dependency versions, the fresh-project build, relevant browser or fixture results, and physical acceptance evidence. Mark profiles with outstanding physical checks as pending.
- [ ] Choose and record the version and prepare release notes.
- [ ] Describe install and rollback steps, including partition or persisted-data implications if relevant.
- [ ] Prepare firmware artifacts from the release commit and record checksums and any flashing offsets required by the chosen method.
- [ ] Record the tag, release URL, and artifact names after publishing.

The GitHub workflow runs on pull requests to `main` and on updates to `main`. Release packaging and publishing are separate tasks.
