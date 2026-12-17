---
name: Add a New Router Model
description: Enable a new ASUS router model in the WiFi 8 AsusWrt-Merlin.ng line, including target.mak, SDK tree files, WWW assets, CI matrix, copy-prebuilt support, model-specific prebuilts, and build verification.
---

# Add a New Router Model

Use this skill when asked to enable a new router model in the WiFi 8 line from
an extracted ASUS GPL tree. The build matrix in
`.github/workflows/github-actions.yml` is the source of truth for supported
models and SDK trees.

## Inputs to establish first

1. **Model and build name**: the `BUILD_NAME` from the GPL's
   `release/src-rt/target.mak`, for example `GT-BN98`.
2. **SDK directory**: for example `src-rt-5.04behnd.4916`.
3. **Profile**: the `PROFILE="..."` value on the model's base target, for
   example `96813GW`.
4. **GPL root**: the extracted ASUS GPL source tree.
5. **Repository root**: this WiFi 8 checkout of
   `Asuswrt-Merlin/asuswrt-merlin.ng-wifi8.gnuton`.
6. **Current branch**: usually a model-specific branch such as `gt-bn98`.

Check that `make <lowercase-model>` maps to `BUILD_NAME=<UPPERCASE-MODEL>`.
Check the target profile for `BCM_WLIMPL` and `UBOOT_DIR` values. The copy
script reads them to select the WL implementation and U-Boot tree.

## 1. Add the target to target.mak

Extract the exact model block from the GPL, including its base definition if
that base is missing from the repo.

```bash
grep -n '^export <MODEL>' "$GPL/release/src-rt/target.mak"
grep -n '^export HND-' release/src-rt/target.mak
grep -n '^export <MODEL>' release/src-rt/target.mak
```

Copy the full block verbatim. Do not invent or trim flags unless the repo needs
a model-specific override that already exists for sibling models.

## 2. Add the target profile file

The build uses:

```text
release/src-rt-<sdk>/targets/<PROFILE>/<PROFILE>.<BUILD_NAME>
```

Example:

```text
release/src-rt-5.04behnd.4916/targets/96813GW/96813GW.GT-BN98
```

Copy the GPL target file when it is missing. Also check
`release/src-rt/Makefile` and the SDK Makefile for model-specific branches that
set DTS selection, image naming, or LED and switch handling.

## 3. Update the SDK tree

Copy and track the model's SDK source and prebuilt files. The build copies
`router-sysdep.<model>` into `router-sysdep` and selects bootloader objects
from the model directory.

Confirm these paths exist after the import:

```text
release/src-rt-<sdk>/router-sysdep.<model-lowercase>/
release/src-rt-<sdk>/bootloaders/obj.<model-lowercase>/
release/src-rt-<sdk>/bootloaders/<UBOOT_DIR>/prebuilt/<MODEL>/
release/src-rt-<sdk>/targets/<PROFILE>/<PROFILE>.<BUILD_NAME>
```

- Copy the full GPL `router-sysdep/` tree. Do not limit the copy to
  `*/prebuilt/`.
- Copy model-specific bootloader objects, per-model U-Boot prebuilts under
  `bootloaders/<UBOOT_DIR>/prebuilt/<MODEL>/`, `hostTools/prebuilt/<MODEL>/`,
  kernel and driver prebuilts, and `bcmdrivers` or dongle `sysdeps/<MODEL>`
  files.
- Copy model-specific DTS files under `release/src-rt-<sdk>/kernel/dts/` and
  bootloader configs under `release/src-rt-<sdk>/bootloaders/build/configs/`
  when the GPL provides them.
- Add the model to every relevant branch and preflight `mkdir -p` list in
  `tools/copy-prebuilt`. Check that the script covers the model's WL
  implementation, U-Boot tree, `router-sysdep` rsync, `bootloaders/obj` copy,
  host tools, and model-specific prebuilts.
- Check hardcoded model lists in `tools/copy-prebuilt` for model-specific assets
  such as `rom/dlna` and `lltd.arm` files. Extend them when the new model has
  files with its own name.
- Run the ignored-file check in section 7 and force-add every binary the build
  expects.

## 4. Update the WWW tree

`tools/copy-prebuilt` in this repository copies `release/src/router/www/sysdep/<MODEL>/`
and matching target, DTS, and bootloader config files. Confirm the copied tree
exists, then check the shared files:

- Add `<MODEL>` to the relevant model lists and filters in
  `release/src/router/www/Makefile`, including USB, traffic analyzer, UI, and
  language filters that apply.
- Copy other model-specific router assets from the GPL, including
  `release/src/router/rom/apps_scripts/runin/<MODEL>/` and `lltd.arm/` icons.
- Check `based_modelid` conditions in `.asp` and `.js` files when the model
  needs different UI behavior. Take only the model-specific changes from the
  GPL.
- Confirm the copied images, scripts, and assets are tracked. Check
  `git status --porcelain=v1 | grep -i '<MODEL>'` and the ignored-file command
  in section 7.

## 5. Add the model to CI and metadata

Edit the `prepare-job` matrix `entries` array in
`.github/workflows/github-actions.yml`. Use the lowercase model name, packaging
model name, and toolchain environment from the model's SDK.

```yaml
'{"model":"<model-lowercase>","asset":"<MODEL>","sdk":"src-rt-5.04behnd.4916","ui":"default","skip":false,"toolchain":"bcm-hnd-ax-5.15.sh"}'
```

Add `rog` or other UI rows only if the model supports that UI. Also update:

- The `Unknown model` valid-values list in the same workflow.
- The `model:asset` list in the manifest publish job.
- The supported model list in `README.md`.

To build only one entry while developing, use the `workflow_dispatch` `model`
input instead of commenting matrix rows out.

## 6. Add copy-prebuilt support and userland prebuilts

Add the model to `tools/copy-prebuilt` in the branch or case for its SDK. Check
every place that copies model-specific files:

1. SDK branch condition and WL/U-Boot selection.
2. `router-sysdep.<model-lowercase>` rsync.
3. `bootloaders/obj.<model-lowercase>` copy.
4. Per-model U-Boot prebuilts under `bootloaders/<UBOOT_DIR>/prebuilt/<MODEL>/`.
5. `hostTools/prebuilt/<MODEL>/` host tools.
6. Model-specific `bcmdrivers`, kernel, RDP, and WL prebuilts.
7. `release/src/router/*/prebuild/<MODEL>` and `prebuilt/<MODEL>` directories.

Run the script from the GPL root with `REPO` set to this checkout. Review the
log for missing files that the build expects.

## 7. Commit ignored prebuilts

`.gitignore` files exclude `*.so` and some binaries. New model files are often
silently left untracked. Force-add them:

```bash
git ls-files --others --ignored --exclude-standard \
  | grep -iE '<MODEL>|<model-lowercase>' \
  > /tmp/<model>-ignored.txt

xargs -r git add -f < /tmp/<model>-ignored.txt
```

Check for missing `protect_srv`, `libbcm`, `httpd`, `rc`, `shared`,
`lighttpd`, `networkmap`, `nt_center`, `wlc_nt`, and other model prebuilts.

## 8. Handle architecture-specific U-Boot and kernel prebuilts

U-Boot and kernel prebuilts are architecture- and model-specific. Do not
overwrite the shared tree with one model's objects. Use the model-specific
directories:

```text
release/src-rt-<sdk>/bootloaders/obj.<model-lowercase>/
release/src-rt-<sdk>/bootloaders/<UBOOT_DIR>/prebuilt/<MODEL>/
```

Check the object architecture against the model target. Mixing AArch64 and
ARM32 objects produces `file format not recognized` errors. Copy missing
objects from the exact model GPL and add them to `tools/copy-prebuilt`.

## 9. Keep matrix-only artifacts

This repository keeps only model artifacts listed in the build matrix.
After updating the matrix and importing files, run:

```bash
tools/prune-nonmatrix-artifacts --check
```

The check derives its allowlist from the matrix and the model profiles. Fix
any reported model trees or prebuilt directories outside the matrix, or update
the script if the new model needs a path the script does not recognize.

## 10. Commit and push

Keep commits focused, for example:

```text
<MODEL>: add target configuration from GPL <version>
CI: add <MODEL> default build
tools/copy-prebuilt: support <MODEL>
<MODEL>: import SDK and WWW files from GPL <version>
<MODEL>: import prebuilts from GPL <version>
<MODEL>: force-add ignored prebuilt binaries
```

Push the model branch and let CI build it. Before merging, re-enable any CI
rows that were temporarily disabled and run the full matrix once.

## 11. CI iteration

Use `gh` with an explicit repository:

```bash
gh run list -R Asuswrt-Merlin/asuswrt-merlin.ng-wifi8.gnuton --branch <branch> --limit 5
gh run view -R Asuswrt-Merlin/asuswrt-merlin.ng-wifi8.gnuton <run-id> --log-failed
```

Fix the first fatal error, commit, push, and repeat. Do not chase known benign
noise unless it is followed by a fatal error.

## Known model-enablement failures

| Symptom | Fix |
| --- | --- |
| `No rule to make target` for a model prebuilt | Copy the missing object from the model GPL and add it to `tools/copy-prebuilt`. |
| `file format not recognized` | Wrong architecture (AArch64 vs ARM32). Copy the object from the exact model GPL. |
| Missing prebuilt in CI | The file is ignored by `.gitignore`; force-add it. |
| Missing WWW page or image | Check `release/src/router/www/sysdep/<MODEL>/` and `release/src/router/www/Makefile`. |
| Missing SDK file or Makefile | Copy the full `router-sysdep.<model>` tree and check `bcmdrivers`, `kernel`, and `hostTools` prebuilts. |
| `prune-nonmatrix-artifacts --check` reports files | Update the matrix entry or the script allowlist for the new model paths. |

## Final verification checklist

- [ ] `target.mak` block matches the GPL
- [ ] target profile file exists
- [ ] `router-sysdep.<model>`, `bootloaders/obj.<model>`, and model-specific SDK files are present and tracked
- [ ] model-specific WWW files are copied and `release/src/router/www/Makefile` lists the model
- [ ] CI matrix, valid-values list, and manifest publish list have the model
- [ ] `copy-prebuilt` handles the model and its SDK
- [ ] complete model-specific U-Boot prebuilts exist
- [ ] ignored prebuilts force-added
- [ ] README model list updated if needed
- [ ] `tools/prune-nonmatrix-artifacts --check` passes
- [ ] `git status` clean
- [ ] CI run succeeds
- [ ] temporarily disabled rows restored if they were disabled

## Guardrails

- Do not overwrite shared model-specific objects in place. Use model
  directories and a build-time selector.
- Do not commit unrelated untracked files or editor swap files.
- Do not delete existing model directories with `git clean`.
- Prefer copying from the exact GPL tree the user provided.
- Keep model branches and builds separate when shared binary variants conflict.
