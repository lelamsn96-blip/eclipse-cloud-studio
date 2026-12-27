# Task contract

A task contract is a machine-readable, review-first description of a proposed change. It is intended to become the boundary between the task queue and a future coding agent.

## Required fields

- contract_version: currently 1.0.
- task_id, title, objective: traceable task identity and outcome.
- target: repository, base branch, and a distinct working branch.
- scope: non-empty allowed path patterns and optional excluded patterns.
- acceptance_criteria: explicit checks that define completion.
- constraints: fixed free-only and deny-by-default controls.

## Validation

Run:

    python scripts/task_contract.py tasks/examples/task-contract.example.json
    python -m unittest discover -s tests -v

The issue intake workflow also reads a contract pasted into the GitHub task issue, validates it, locks the target to this studio repository and main branch, and posts a review report. The intake parser accepts one JSON contract object embedded in the issue body.

A valid result means only that the JSON contract is structurally acceptable and correctly targets this repository. The validator does not execute code, grant GitHub permissions, create branches, or authorize an agent to act.

## Safety boundaries

- Unknown fields are rejected so new permissions cannot silently appear.
- The budget must remain free_only.
- Network access, secrets access, shell commands, paid services, destructive actions, and public release must all remain false.
- Path traversal and protected GitHub workflow paths are rejected.
- Issue text is untrusted input; it is parsed as data and never evaluated as a command.
- A future executor must independently verify repository/branch permissions and human approval; it must not trust a contract file as authorization.
- The task contract is not a security sandbox. Real isolation must be enforced by the runtime and GitHub permissions.

## Current target

The example targets this studio repository only. The separate Unreal game repository has not yet been created or authorized. Do not redirect tasks to legacy ECLIPSE repositories.
