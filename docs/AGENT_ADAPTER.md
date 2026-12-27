# Agent adapter scaffold

This is a provider-neutral integration boundary, not a connected coding agent.

## Current state

- Provider: none selected.
- Credentials: none configured or stored.
- Network access: disabled.
- Repository write access: disabled.
- Shell execution: disabled.
- Background execution: disabled.
- Budget policy: free-only.
- Current operation: manual review and planning only.

`config/agent-provider.json` is deliberately a disconnected configuration. `scripts/agent_adapter.py` validates that safe state and emits a capability report. It never contacts a service, reads credentials, generates code, edits the repository, or launches Unreal.

## What must be verified before connection

A future provider must be available to this user under its age and account eligibility terms, offer a genuinely usable free tier, support the required coding workflow, and provide suitable privacy and repository-permission controls. No provider should be chosen based on assumed free access. Never paste API keys into issues, dashboard fields, source files, or chat.

Even after a provider is verified, begin with read-only planning and a disposable branch. Repository writes, command execution, cloud compute, and Unreal builds need separate review and explicit permission. A provider connection alone does not supply an Unreal-capable GPU runner.

## Validation

    python scripts/agent_adapter.py config/agent-provider.json

Expected output: `valid_disconnected_scaffold`, with all code-generation and execution capabilities false.
