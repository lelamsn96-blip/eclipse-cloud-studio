# Agent proposal intake

This stage defines a strict hand-off for a future coding agent to submit a proposed file-change manifest and optional unified diff.

## Run

```bash
python scripts/proposal_intake.py tasks/examples/task-contract.example.json proposal.json --diff proposal.patch --output proposal-review.json
```

The proposal must identify the same task, exact repository, base branch, and working branch as the validated contract. Each changed path is checked against allowed and excluded glob patterns. Traversal paths, protected runtime configuration, workflow files, duplicate paths, unsupported change types, malformed evidence, and oversized diffs are rejected. Common credential/private-key patterns produce warnings.

## Important limits

- A valid result means only that the manifest is structurally eligible for human review.
- Supplied test/build evidence is unverified agent-provided text; this tool does not rerun it.
- The patch is not parsed into repository files, applied, committed, or merged.
- Every result keeps dispatch, patch application, and automatic merge disabled.
- This is a review boundary, not a security guarantee or an active AI agent.
