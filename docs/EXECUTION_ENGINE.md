# Execution engine foundation (dry-run only)

## What it does today

`scripts/execution_engine.py` reads a validated task contract and produces a deterministic JSON execution manifest. It checks:

- Repository is exactly `lelamsn96-blip/eclipse-cloud-studio`.
- Base branch is `main` and the proposed working branch starts with `agent/`.
- The contract stays free-only and denies network, secrets, shell commands, paid services, destructive actions, and public release.
- The allowed-path scope is present.
- Human approval, a compliant coding agent, background execution, and a runner have been explicitly supplied as readiness signals.

The default result is blocked because the agent and runner are not configured. Even if every readiness signal is supplied in a unit test, the result remains a review-only manifest and `dispatch_allowed` remains false.

## Run locally or in CI

    python scripts/execution_engine.py tasks/examples/task-contract.example.json --output /tmp/execution-manifest.json

This command only writes the requested manifest output. It does not execute task instructions, invoke a shell, create a branch, edit project source, access secrets, connect to a model provider, or start Unreal Engine.

## What it does not do

- No task code execution or arbitrary command runner.
- No autonomous repository writes or pull-request creation.
- No model-provider connection.
- No Unreal Engine installation, GPU session, packaging, or game preview.
- No paid resources or automatic billing.
- No automatic merge or public release.

## Conditions for a future real executor

A future implementation would need a verified age-eligible and terms-compliant provider, a sustainable free quota, isolated disposable workspaces, narrowly scoped repository permissions, protected credentials, human approval, auditable logs, automated tests, and pull-request review. An Unreal-capable runner is a separate requirement. Do not change the disabled runtime settings until those prerequisites are verified.

**Current truth:** ECLIPSE CLOUD STUDIO has intake validation, planning, queue management, and a dry-run execution assessment. It is not yet an autonomous coding agent or an Unreal cloud workstation.
