#!/usr/bin/env bash
set -euo pipefail

skill_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

if [[ -n "${PECTOR_REPO:-}" && -x "${PECTOR_REPO}/tools/pector-agent" ]]; then
  pector_agent="${PECTOR_REPO}/tools/pector-agent"
  repo_root="${PECTOR_REPO}"
else
  repo_root="$(cd "${skill_dir}/../../.." && pwd)"
  if [[ -x "${repo_root}/tools/pector-agent" ]]; then
    pector_agent="${repo_root}/tools/pector-agent"
  elif [[ -x "./tools/pector-agent" ]]; then
    repo_root="$(pwd)"
    pector_agent="./tools/pector-agent"
  else
    pector_agent="pector-agent"
    repo_root="<path-to-pector-repo>"
  fi
fi

"${pector_agent}" init

cat <<MSG

Pector Clap is ready in this repository.

Optional global skill locations:
  Codex/OpenCode portable: ~/.agents/skills/pector-clap
  Claude Code: ~/.claude/skills/pector-clap
  OpenCode native: ~/.config/opencode/skills/pector-clap

Example:
  mkdir -p ~/.agents/skills
  cp -R "${skill_dir}" ~/.agents/skills/pector-clap

Start listening:
  "${pector_agent}" listen

If this skill is copied outside the pector repository, set:
  export PECTOR_REPO="${repo_root}"
MSG
