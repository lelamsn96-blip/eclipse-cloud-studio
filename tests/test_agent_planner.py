import unittest
from scripts.agent_planner import build_plan

class AgentPlannerTests(unittest.TestCase):
    def test_unreal_classification(self):
        self.assertIn("Unreal gameplay / systems", build_plan("Create a boss combat system in Unreal Engine 5"))
    def test_bugfix_classification(self):
        self.assertIn("Bug fix / diagnostics", build_plan("Fix crash when loading a level"))
    def test_sensitive_request_requires_approval(self):
        self.assertIn("Approval required", build_plan("Delete all old project files"))
    def test_empty_title_rejected(self):
        with self.assertRaisesRegex(ValueError, "title"):
            build_plan(" ")
    def test_plan_does_not_claim_execution(self):
        plan = build_plan("Create a texture")
        self.assertIn("Plan only", plan)
        self.assertIn("no external AI model was called", plan)

if __name__ == "__main__":
    unittest.main()
