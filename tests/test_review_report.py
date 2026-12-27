import unittest
from scripts.review_report import assess

class ReviewReportTests(unittest.TestCase):
    def test_review_always_required(self):
        report = assess(["scripts/game.py"])
        self.assertEqual(report["decision"], "review_required")
        self.assertFalse(report["automatic_merge"])
    def test_workflow_is_protected(self):
        report = assess([".github/workflows/deploy.yml"])
        self.assertTrue(report["protected_files"])
    def test_provider_config_is_protected(self):
        self.assertTrue(assess(["config/agent-provider.json"])["protected_files"])
    def test_secret_pattern_is_flagged(self):
        report = assess(["README.md"], "API_KEY = abcdefgh12345678")
        self.assertTrue(any("credential" in x for x in report["findings"]))
    def test_unsafe_path_is_flagged(self):
        self.assertTrue(assess(["../outside.txt"])["protected_files"])
    def test_empty_paths_are_flagged(self):
        self.assertTrue(assess([])["findings"])

if __name__ == "__main__":
    unittest.main()
