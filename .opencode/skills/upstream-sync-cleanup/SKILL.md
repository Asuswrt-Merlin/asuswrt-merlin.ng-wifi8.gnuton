---
name: Upstream Sync Cleanup
description: Merge upstream/fork changes into this repository without reintroducing legacy SDK trees or prebuilt artifacts for models outside the GitHub build matrix
---

# Upstream Sync Cleanup

Use this skill when merging or syncing code from an upstream/fork repository into
this repository, or when checking that no legacy SDKs or non-matrix prebuilt
artifacts have been reintroduced.

The build matrix in `.github/workflows/github-actions.yml` is the source of
truth. At the time of writing it contains only `gt-bn98` using
`src-rt-5.04behnd.4916`, but always read the current workflow instead of
assuming that.

## Tool

Use the repository script:

```bash
tools/prune-nonmatrix-artifacts --check   # report and exit 1 if unwanted dirs exist
tools/prune-nonmatrix-artifacts --apply   # delete unwanted dirs and stage deletions
```

The script derives the allowlist from the workflow matrix:

- Keeps SDK trees whose names are listed in the matrix (`release/src-rt-*`).
- Removes other `release/src-rt-*` legacy SDK trees.
- Keeps prebuild/prebuilt subdirectories named after matrix models, chip numbers
  derived from the matrix models' target profiles (`BRCM_CHIP`), and generic
  allowlisted helpers (`arm-glibc`, `default`, `installbin`).
- Removes other subdirectories under `prebuild/` and `prebuilt/`.
- Removes `router-sysdep.<model>` and `bootloaders/obj.<model>` trees for models
  not in the matrix.
- Removes non-matrix model directories under `dongle/sysdeps`.

`--apply` stages deletions so it can resolve modify/delete conflicts and
reintroduced files during a merge. It does not commit anything.

## Merge workflow

1. Inspect the matrix and current state:

   ```bash
   git status --short
   sed -n '/entries=(/,/)/p' .github/workflows/github-actions.yml
   tools/prune-nonmatrix-artifacts --check
   ```

2. Fetch the upstream/fork remote and preview additions in sensitive paths:

   ```bash
   git fetch upstream
   git diff --name-only --diff-filter=A HEAD...upstream/main -- release | \
     grep -E 'src-rt-|prebuild|prebuilt' || true
   ```

3. Merge without committing yet:

   ```bash
   git merge --no-commit --no-ff upstream/main
   ```

4. Resolve normal code conflicts first. For conflicts in legacy SDKs or removed
   prebuilt/model paths, let the prune script remove them instead of restoring
   the files:

   ```bash
   tools/prune-nonmatrix-artifacts --apply
   ```

5. Verify and commit the merge:

   ```bash
   tools/prune-nonmatrix-artifacts --check
   git diff --cached --check
   git status --short
   git commit
   ```

## Rules and cautions

- Keep `main`/pristine upstream history separate from the cleanup branch; merge
  upstream into the feature/build branch (for example `gt-bn98`), not into the
  pristine mirror.
- Keep cleanup commits identifiable; do not amend or squash them into upstream
  commits.
- Do not use `git merge -s ours` or blindly rely on `-X ours`: new upstream files
  can still appear inside deleted directories.
- Do not rely on `.gitignore`; these files are tracked in upstream commits.
- Preserve generic prebuilts needed by matrix models (currently
  `airiq/prebuilt/arm-glibc`, chip `6813`, and shared `default` sysdeps).
- If the workflow matrix is restructured so the script cannot parse entries,
  update `tools/prune-nonmatrix-artifacts` in the same change; `--check` should
  return clean afterward.
- Optional guard: add a CI step running
  `tools/prune-nonmatrix-artifacts --check` so merges/PRs that reintroduce
  artifacts fail automatically.
