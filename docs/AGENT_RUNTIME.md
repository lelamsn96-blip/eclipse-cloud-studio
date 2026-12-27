# Agent runtime: current mode and future requirements

## Current mode: chat-driven coding operator

When the owner requests a task in a ChatGPT conversation with the GitHub integration available, ChatGPT can:
1. Inspect the approved repository and relevant files.
2. Propose a scoped change.
3. Create or update files through the connected GitHub integration.
4. Trigger or inspect repository validation workflows.
5. Report commit identifiers, workflow results, and any unverified behavior.

This is real, tool-mediated repository work. It is not a persistent background agent. It does not keep running after the conversation ends, monitor the task queue continuously, or autonomously build Unreal projects.

## Current automated intake layer

GitHub Actions receives new task issues, generates a deterministic planning response, parses an optional JSON task contract, validates its structure, and confirms that the target is this studio repository on main. The result is posted as an issue comment. This is an intake validator and planning workflow, not a coding agent or executor. It does not create branches, write source files, run arbitrary task commands, or execute Unreal.

## Why background model execution is disabled

The studio must remain free-only and comply with the model provider's terms and age requirements. Do not select a provider merely because an old tutorial calls it free. Verify current account eligibility, age requirements, country availability, model quotas, data handling, and whether the free allowance is actually sufficient.

No provider is currently configured in config/studio.json; agent.enabled and agent.background_execution must remain false until a compliant option is independently verified.

## Requirements before enabling a background agent

- A provider and runtime with terms compatible with the intended user and project.
- A verified, sustainable free allowance; no billing account, paid credits, or automatic upgrade.
- Credentials stored only as protected repository/environment secrets, never in issues, chat, commits, logs, or client-side dashboard code.
- Manual dispatch or an explicit maintainer approval gate; issue text alone is never authorization.
- A dedicated branch and workspace with access limited to the approved repository.
- No arbitrary commands, secret access, permission changes, destructive operations, billing changes, or public releases by default.
- Automated tests and a pull request for human review; never merge or publish automatically.
- Clear logs that distinguish generated suggestions, files actually changed, tests actually run, and results not verified.

## Unreal runner remains separate

A model that can edit source code does not provide Unreal Engine, a GPU, or a running game preview. A real Unreal build requires a compatible runner and successful build evidence. Keep cloud_runner.enabled false until that infrastructure is verified.

## Configuration truth

- autonomous_execution_target: the desired future capability.
- execution_mode_current: what is available today (chat_assisted plus GitHub intake planning).
- agent.enabled: whether a background model-backed agent is configured (currently false).
- cloud_runner.enabled: whether an Unreal-capable runner is configured (currently false).

## Execution-engine foundation

The repository now includes `scripts/execution_engine.py`, which evaluates task-contract and runtime readiness signals and emits a dry-run manifest. It is deliberately non-dispatching: `dispatch_allowed` is always false and no task actions are performed. CI verifies that the current configuration produces a blocked, review-only manifest. See [EXECUTION_ENGINE.md](EXECUTION_ENGINE.md).

## Provider-neutral adapter

A disconnected adapter scaffold now lives in `config/agent-provider.json` and `scripts/agent_adapter.py`. It validates the disabled integration state without contacting a provider or reading credentials. See [AGENT_ADAPTER.md](AGENT_ADAPTER.md). No provider has been connected.

## Agent runtime packet builder

The next hand-off layer is implemented in `scripts/agent_runtime.py`. It validates a contract, checks the exact repository and branch, preserves allowed/excluded paths and free-only constraints, adds deterministic planning and guardrails, and emits a bounded JSON packet. A valid result is `prepared_packet_only` / `waiting_for_agent`; it does not mean an agent is connected or running. No provider, credentials, network, shell, repository writes, or Unreal runner are invoked. See [AGENT_RUNTIME_PACKET.md](AGENT_RUNTIME_PACKET.md).
