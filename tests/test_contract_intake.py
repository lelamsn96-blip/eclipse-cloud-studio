import json
import unittest

from scripts.contract_intake import build_report, extract_contract


def valid_contract():
    return {
        "contract_version": "1.0",
        "task_id": "DRAFT-12345678",
        "title": "Add a dodge mechanic",
        "objective": "Prepare a reviewable dodge mechanic implementation.",
        "target": {
            "repository": "lelamsn96-blip/eclipse-cloud-studio",
            "base_branch": "main",
            "working_branch": "agent/add-dodge-mechanic-12345",
        },
        "scope": {
            "allowed_paths": ["scripts/**", "tests/**"],
            "excluded_paths": [".github/workflows/**"],
        },
        "acceptance_criteria": ["Tests pass.", "Changes remain in approved paths."],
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


class ContractIntakeTests(unittest.TestCase):
    def test_extracts_inline_contract(self):
        body = "### Desired result\n" + json.dumps(valid_contract())
        contract, error = extract_contract(body)
        self.assertIsNone(error)
        self.assertEqual(contract["task_id"], "DRAFT-12345678")

    def test_extracts_fenced_contract(self):
        body = "json code block\n" + json.dumps(valid_contract()) + "\nend block"
        report, accepted = build_report(body)
        self.assertTrue(accepted)
        self.assertIn("Contract structure accepted", report)

    def test_rejects_missing_contract(self):
        report, accepted = build_report("Just a plain task description.")
        self.assertFalse(accepted)
        self.assertIn("No task contract JSON", report)

    def test_rejects_other_repository(self):
        data = valid_contract()
        data["target"]["repository"] = "someone/another-repo"
        report, accepted = build_report(json.dumps(data))
        self.assertFalse(accepted)
        self.assertIn("target.repository", report)

    def test_rejects_non_agent_branch(self):
        data = valid_contract()
        data["target"]["working_branch"] = "main"
        report, accepted = build_report(json.dumps(data))
        self.assertFalse(accepted)
        self.assertIn("working_branch", report)

    def test_rejects_multiple_contracts(self):
        encoded = json.dumps(valid_contract())
        contract, error = extract_contract(encoded + "\n" + encoded)
        self.assertIsNone(contract)
        self.assertIn("More than one", error)


if __name__ == "__main__":
    unittest.main()
