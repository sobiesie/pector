#!/usr/bin/env bash
set -euo pipefail

skill_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

if [[ -n "${PECTOR_REPO:-}" && -x "${PECTOR_REPO}/tools/pector-agent" ]]; then
  exec "${PECTOR_REPO}/tools/pector-agent" listen "$@"
fi

repo_root="$(cd "${skill_dir}/../../.." && pwd)"
if [[ -x "${repo_root}/tools/pector-agent" ]]; then
  exec "${repo_root}/tools/pector-agent" listen "$@"
fi

if [[ -x "./tools/pector-agent" ]]; then
  exec "./tools/pector-agent" listen "$@"
fi

exec pector-agent listen "$@"
