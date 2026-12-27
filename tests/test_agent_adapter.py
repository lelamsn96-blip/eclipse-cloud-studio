import unittest

from scripts.agent_adapter import inspect_adapter


def config():
    return {
        "schema_version": 1,
        "adapter": "provider_neutral_agent_adapter",
        "enabled": False,
        "mode": "manual_review_only",
        "provider_id": None,
        "endpoint_configured": False,
        "credential_reference_configured": False,
        "background_execution": False,
        "repository_write_access": False,
        "network_access": False,
        "shell_execution": False,
        "budget_mode": "free_only",
        "status": "disconnected",
    }


class AgentAdapterTests(unittest.TestCase):
    def test_valid_scaffold_stays_disconnected(self):
        report = inspect_adapter(config())
        self.assertEqual(report["status"], "valid_disconnected_scaffold")
        self.assertFalse(report["connected"])
        self.assertFalse(report["can_generate_code"])
        self.assertFalse(report["can_write_repository"])
        self.assertFalse(report["can_run_commands"])
        self.assertFalse(report["can_start_unreal"])

    def test_rejects_enabled_background_execution(self):
        data = config()
        data["background_execution"] = True
        report = inspect_adapter(data)
        self.assertEqual(report["status"], "invalid")
        self.assertTrue(any("background_execution" in x for x in report["findings"]))

    def test_rejects_provider_or_credentials(self):
        data = config()
        data["provider_id"] = "some-provider"
        data["credential_reference_configured"] = True
        report = inspect_adapter(data)
        self.assertEqual(report["status"], "invalid")
        self.assertTrue(any("provider" in x.lower() for x in report["findings"]))
        self.assertTrue(any("credential" in x.lower() for x in report["findings"]))

    def test_rejects_non_free_budget(self):
        data = config()
        data["budget_mode"] = "paid"
        report = inspect_adapter(data)
        self.assertTrue(any("free_only" in x for x in report["findings"]))


if __name__ == "__main__":
    unittest.main()
