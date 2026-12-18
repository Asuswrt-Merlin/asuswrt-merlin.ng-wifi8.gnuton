# AGENTS.md - AsusWrt-Merlin.ng (WiFi 8)

This repository is the WiFi 8 firmware line of GNUton's AsusWrt-Merlin.ng fork.
The build matrix in `.github/workflows/github-actions.yml` is the source of
truth for supported models and SDK trees.

## Writing Style
- Before writing or editing code comments, commit messages, pull request
  descriptions, documentation, README files, changelogs, or release notes, load
  the `anti-slop` skill and apply it to the text.
- For short items such as comments and commit subjects, apply the skill's rules
  and quick checks directly.
- For longer prose, run the skill's rewrite or detect pass and its completeness
  verifier with a fresh-context subagent.
- The skill is installed globally at
  `~/.config/opencode/skills/anti-slop/SKILL.md`. If it is not listed as a
  skill, read that file directly.

## Model Additions
- Use the skill at `.opencode/skills/add-new-model/SKILL.md` when enabling a
  new model.
- Use `tools/prune-nonmatrix-artifacts --check` to confirm no model artifacts
  outside the build matrix remain.
