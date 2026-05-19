---
name: pector-clap
description: Configure and run pector as a local double-clap trigger for coding agents and shell commands. Use when the user wants hands-free clap activation, microphone-based double-clap detection, agent launch commands such as codex, claude, opencode, or clu open, or customization of pector profiles, microphone settings, sensitivity thresholds, cooldowns, and safety confirmation.
---

# Pector Clap

Use the repository's `tools/pector-agent` wrapper. It stores user preferences in `~/.config/pector/agent.yml` by default and keeps customizable behavior outside the skill itself.

If the skill has been copied outside the pector repository, set `PECTOR_REPO=/path/to/pector` before running helper scripts, or run `tools/pector-agent` directly from a pector checkout.

## Quick Start

From the pector repository root:

```bash
tools/pector-agent init
tools/pector-agent check
tools/pector-agent listen
```

Use `PECTOR_AGENT_CONFIG=/path/to/agent.yml` when the user wants a project-specific or temporary configuration.

## Common Tasks

Initialize or reset config:

```bash
tools/pector-agent init
tools/pector-agent init --force
```

List and switch profiles:

```bash
tools/pector-agent profile list
tools/pector-agent profile use claude
tools/pector-agent profile use opencode
```

Create a custom profile:

```bash
tools/pector-agent profile create clu-open clu open
tools/pector-agent profile create run-tests npm test
```

Edit config values:

```bash
tools/pector-agent set trigger.max_clap_gap_seconds 0.65
tools/pector-agent set trigger.cooldown_seconds 4
tools/pector-agent set --profile coding action.confirm_before_run true
tools/pector-agent set --profile coding action.working_dir ~/Documents/GitHub/my-project
```

Run once for testing:

```bash
tools/pector-agent listen --profile safe --once --debug
```

Calibrate sensitivity:

```bash
tools/pector-agent calibrate 12
```

## Customization Guidance

Prefer safe, reversible edits to `~/.config/pector/agent.yml`.

- For missed claps, lower `trigger.onset_threshold` slightly or increase `trigger.max_clap_gap_seconds`.
- For false triggers, raise `trigger.onset_threshold`, raise `trigger.silence_threshold_db`, or increase `trigger.cooldown_seconds`.
- For slower double claps, increase `trigger.max_clap_gap_seconds`.
- For users who want a safety gate, set `action.confirm_before_run` to `true` on the active profile.
- For arbitrary commands, create a profile instead of overwriting the default profiles.

Never configure destructive commands such as delete, reset, force-push, purchase, or send-message actions without explicit confirmation of the exact command and profile.

## Agent Commands

Good profile commands include:

```bash
tools/pector-agent profile create codex-open codex open
tools/pector-agent profile create claude claude
tools/pector-agent profile create opencode opencode
tools/pector-agent profile create clu-open clu open
```

If a command is not installed, explain that pector is configured but the user's agent CLI still needs to be installed or added to `PATH`.

## Helper Scripts

- `scripts/start-listener.sh` starts `tools/pector-agent listen`.
- `scripts/install.sh` creates the config and prints optional copy targets for global agent discovery.
