import unittest

from scripts.task_contract import validate_contract


def valid_contract():
    return {
        "contract_version": "1.0",
        "task_id": "STUDIO-020",
        "title": "Document the agent workflow",
        "objective": "Create a clear, reviewable implementation guide.",
        "target": {
            "repository": "lelamsn96-blip/eclipse-cloud-studio",
            "base_branch": "main",
            "working_branch": "agent/studio-020-docs",
        },
        "scope": {
            "allowed_paths": ["docs/**", "README.md"],
            "excluded_paths": [".github/workflows/**"],
        },
        "acceptance_criteria": [
            "The guide explains current limitations.",
            "Validation tests pass.",
        ],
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


class TaskContractTests(unittest.TestCase):
    def test_valid_contract(self):
        self.assertEqual(validate_contract(valid_contract()), [])

    def test_rejects_missing_and_extra_keys(self):
        data = valid_contract()
        data["unexpected"] = True
        del data["objective"]
        errors = validate_contract(data)
        self.assertTrue(any("Missing keys" in error for error in errors))
        self.assertTrue(any("Unexpected keys" in error for error in errors))

    def test_rejects_paid_budget(self):
        data = valid_contract()
        data["constraints"]["budget_mode"] = "paid"
        self.assertTrue(any("free_only" in error for error in validate_contract(data)))

    def test_rejects_enabled_secret_or_shell_access(self):
        for key in ("secrets_access", "shell_commands", "network_access"):
            data = valid_contract()
            data["constraints"][key] = True
            self.assertTrue(any(key in error for error in validate_contract(data)))

    def test_rejects_path_traversal(self):
        data = valid_contract()
        data["scope"]["allowed_paths"] = ["docs/../../secrets"]
        self.assertTrue(any("invalid or protected" in error for error in validate_contract(data)))

    def test_rejects_protected_workflow_paths(self):
        data = valid_contract()
        data["scope"]["allowed_paths"] = [".github/workflows/**"]
        self.assertTrue(any("invalid or protected" in error for error in validate_contract(data)))

    def test_rejects_same_base_and_working_branch(self):
        data = valid_contract()
        data["target"]["working_branch"] = "main"
        self.assertTrue(any("differ" in error for error in validate_contract(data)))

    def test_rejects_empty_acceptance_criteria(self):
        data = valid_contract()
        data["acceptance_criteria"] = []
        self.assertTrue(any("acceptance_criteria" in error for error in validate_contract(data)))

    def test_rejects_non_object(self):
        self.assertTrue(validate_contract([]))


if __name__ == "__main__":
    unittest.main()
