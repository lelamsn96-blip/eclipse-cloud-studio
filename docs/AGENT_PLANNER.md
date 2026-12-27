# Deterministic task planner

## What it does

`scripts/agent_planner.py` accepts a task title and optional description, classifies the request into a broad workstream, and produces a proposed plan with acceptance checks.

Supported workstreams:
- Unreal gameplay and systems
- Game assets and presentation
- Bug fixes and diagnostics
- Documentation and planning

The GitHub issue intake workflow runs this planner for task issues and posts its output as a comment.

## What it does not do

The planner is deterministic Python logic. It does not call an LLM, understand a game project like a human developer, edit project files, run arbitrary commands, create assets, launch Unreal Engine, or build a game. A successful planner run means only that a plan was generated.

## Local validation

```bash
python scripts/agent_planner.py --title "Create a boss combat prototype" --body "Plan the first encounter"
python -m unittest discover -s tests -v
```

The planner writes `agent-plan.md` by default. Do not treat generated plans as authorization to perform the work.

## Approval and security

The planner flags a small set of sensitive-operation keywords. This is a convenience warning, not a complete security filter. Human review is still required for every plan. Issue text is untrusted input and must never be treated as permission to access secrets, change repository permissions, incur costs, delete data, or publish releases.

## Next step

A real coding agent requires a separately selected model provider and runtime. Before connecting one, verify its current free-tier terms, isolate its workspace, restrict it to an explicitly approved repository and branch, and require pull-request review. The studio currently has no model endpoint or autonomous code-editing runtime configured.
