# Agent runtime packet builder

## Purpose

`scripts/agent_runtime.py` is the next runtime layer: it accepts a task contract, validates it with the existing contract validator, verifies the exact studio repository and branch rules, and prepares a bounded, machine-readable work packet for a future model-backed coding agent.

## Usage

```bash
python scripts/agent_runtime.py tasks/examples/task-contract.example.json --output /tmp/agent-work-packet.json
```

A valid packet has mode `prepared_packet_only` and status `waiting_for_agent`. This means the task is prepared, not running. The output contains the task objective, exact repository target, allowed and excluded paths, acceptance checks, free-only constraints, deterministic work plan, and agent guardrails.

## Security and current limitations

- Task text is treated as untrusted data; it cannot override runtime guardrails.
- Invalid contracts, wrong repositories, and invalid branches are rejected.
- The packet has a 24 KB size limit.
- No provider is called; no credentials or network are read.
- No repository file is edited, no shell command is run, and no Unreal build starts.
- Dispatch and automatic merge remain disabled.

This creates a stable hand-off format for a future eligible, verified provider integration. It is not itself an autonomous coding agent. Provider connection and an Unreal-capable runner remain separate, unconfigured stages.
