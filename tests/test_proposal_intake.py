import unittest
from tests.test_execution_engine import valid_contract
from scripts.proposal_intake import validate_proposal

def valid_proposal():
    contract = valid_contract()
    return contract, {
        "proposal_version": "1.0",
        "task_id": contract["task_id"],
        "repository": contract["target"]["repository"],
        "base_branch": contract["target"]["base_branch"],
        "working_branch": contract["target"]["working_branch"],
        "files": [{"path": "scripts/example.py", "change": "added"}],
        "validation_evidence": [{"command": "python -m unittest", "result": "completed by submitting agent"}],
    }

class ProposalIntakeTests(unittest.TestCase):
    def test_valid_proposal_is_review_only(self):
        contract, proposal = valid_proposal()
        result = validate_proposal(contract, proposal)
        self.assertTrue(result["proposal_valid"])
        self.assertEqual(result["status"], "review_required")
        self.assertFalse(result["dispatch_allowed"])
        self.assertFalse(result["patch_applied"])
        self.assertFalse(result["automatic_merge"])

    def test_rejects_wrong_repository_and_task(self):
        contract, proposal = valid_proposal()
        proposal["repository"] = "other/repo"
        proposal["task_id"] = "OTHER-1"
        self.assertFalse(validate_proposal(contract, proposal)["proposal_valid"])

    def test_rejects_excluded_and_out_of_scope_paths(self):
        contract, proposal = valid_proposal()
        proposal["files"] = [
            {"path": ".github/workflows/new.yml", "change": "added"},
            {"path": "dashboard/index.html", "change": "modified"},
        ]
        result = validate_proposal(contract, proposal)
        self.assertFalse(result["proposal_valid"])
        self.assertGreaterEqual(len(result["validation_errors"]), 2)

    def test_rejects_traversal_and_protected_configuration(self):
        contract, proposal = valid_proposal()
        proposal["files"] = [
            {"path": "../secrets.txt", "change": "added"},
            {"path": "config/agent-provider.json", "change": "modified"},
        ]
        self.assertFalse(validate_proposal(contract, proposal)["proposal_valid"])

    def test_detects_possible_secret_and_missing_evidence(self):
        contract, proposal = valid_proposal()
        proposal["validation_evidence"] = []
        result = validate_proposal(contract, proposal, "api_key=abcdefghijk")
        self.assertTrue(result["proposal_valid"])
        self.assertTrue(result["warnings"])
        self.assertFalse(result["patch_applied"])

    def test_rejects_oversized_diff(self):
        contract, proposal = valid_proposal()
        result = validate_proposal(contract, proposal, "x" * 131073)
        self.assertFalse(result["proposal_valid"])

if __name__ == "__main__":
    unittest.main()
