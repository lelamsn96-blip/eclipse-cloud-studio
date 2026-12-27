import json
import tempfile
import unittest
from pathlib import Path

from scripts.execution_engine import assess_execution
from scripts.task_contract import validate_contract


def valid_contract():
    return {
        "contract_version": "1.0",
        "task_id": "DRAFT-87654321",
        "title": "Add a dodge mechanic",
        "objective": "Prepare a reviewable dodge mechanic implementation.",
        "target": {
            "repository": "lelamsn96-blip/eclipse-cloud-studio",
            "base_branch": "main",
            "working_branch": "agent/dodge-mechanic-87654",
        },
        "scope": {
            "allowed_paths": ["scripts/**", "tests/**"],
            "excluded_paths": [".github/workflows/**"],
        },
        "acceptance_criteria": ["Tests pass."],
        "constraints": {
            "budget_mode": "free_only",
            "network_access": False,
            "secrets_access": False,
            "shell_commands": False,
            "paid_services": False,
            "destructive_actions": False,
            "public_release": False,
        },
    }


class ExecutionEngineTests(unittest.TestCase):
    def test_default_is_blocked_and_never_dispatches(self):
        result = assess_execution(valid_contract())
        self.assertEqual(result["status"], "blocked")
        self.assertFalse(result["dispatch_allowed"])
        self.assertEqual(result["mode"], "dry_run_only")
        self.assertEqual(result["actions_performed"], [])

    def test_reports_missing_human_approval(self):
        result = assess_execution(valid_contract(), agent_enabled=True,
                                  background_execution=True, runner_enabled=True)
        self.assertTrue(any("approval" in item.lower() for item in result["findings"]))
        self.assertFalse(result["dispatch_allowed"])

    def test_rejects_wrong_repository_and_branch(self):
        contract = valid_contract()
        contract["target"]["repository"] = "owner/other"
        contract["target"]["working_branch"] = "main"
        result = assess_execution(contract, approval_granted=True,
                                  agent_enabled=True, background_execution=True,
                                  runner_enabled=True)
        self.assertTrue(any("repository" in item.lower() for item in result["findings"]))
        self.assertTrue(any("agent/" in item for item in result["findings"]))

    def test_rejects_paid_or_dangerous_permissions(self):
        contract = valid_contract()
        contract["constraints"]["paid_services"] = True
        result = assess_execution(contract, approval_granted=True,
                                  agent_enabled=True, background_execution=True,
                                  runner_enabled=True)
        self.assertTrue(any("paid_services" in item for item in result["findings"]))

    def test_even_fully_satisfied_gates_never_enable_dispatch(self):
        result = assess_execution(valid_contract(), approval_granted=True,
                                  agent_enabled=True, background_execution=True,
                                  runner_enabled=True)
        self.assertEqual(result["status"], "eligible_for_manual_review")
        self.assertFalse(result["dispatch_allowed"])
        self.assertEqual(result["actions_performed"], [])

    def test_contract_schema_is_still_valid(self):
        self.assertEqual(validate_contract(valid_contract()), [])


if __name__ == "__main__":
    unittest.main()
