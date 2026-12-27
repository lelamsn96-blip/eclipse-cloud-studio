import json
import tempfile
import unittest
from pathlib import Path

from scripts.task_manager import add_task, load_queue, save_queue, update_task


class TaskManagerTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.path = Path(self.tmp.name) / "queue.json"
        self.data = {"schema_version": 1, "tasks": []}
        save_queue(self.data, self.path)

    def tearDown(self):
        self.tmp.cleanup()

    def test_add_and_persist_task(self):
        add_task(self.data, "T-1", "Test task")
        save_queue(self.data, self.path)
        loaded = load_queue(self.path)
        self.assertEqual(loaded["tasks"][0]["status"], "planned")
        self.assertEqual(loaded["tasks"][0]["max_retries"], 2)

    def test_dependency_blocks_ready_state(self):
        add_task(self.data, "T-1", "Parent")
        child = add_task(self.data, "T-2", "Child")
        child["depends_on"] = ["T-1"]
        with self.assertRaisesRegex(ValueError, "Dependencies"):
            update_task(self.data, "T-2", status="ready")

    def test_valid_transition_and_dependency(self):
        parent = add_task(self.data, "T-1", "Parent")
        child = add_task(self.data, "T-2", "Child")
        child["depends_on"] = ["T-1"]
        update_task(self.data, "T-1", status="ready")
        update_task(self.data, "T-1", status="running")
        update_task(self.data, "T-1", status="validating")
        update_task(self.data, "T-1", status="completed")
        update_task(self.data, "T-2", status="ready")
        self.assertEqual(child["status"], "ready")

    def test_invalid_transition_rejected(self):
        add_task(self.data, "T-1", "Task")
        with self.assertRaisesRegex(ValueError, "Invalid transition"):
            update_task(self.data, "T-1", status="completed")

    def test_retry_limit_is_bounded(self):
        task = add_task(self.data, "T-1", "Task")
        task["status"] = "failed"
        update_task(self.data, "T-1", retry=True)
        task["status"] = "failed"
        update_task(self.data, "T-1", retry=True)
        task["status"] = "failed"
        with self.assertRaisesRegex(ValueError, "Retry limit"):
            update_task(self.data, "T-1", retry=True)

    def test_approval_gate(self):
        task = add_task(self.data, "T-1", "Sensitive task")
        task["approval_required"] = True
        with self.assertRaisesRegex(ValueError, "approval"):
            update_task(self.data, "T-1", status="ready")
        update_task(self.data, "T-1", approve=True)
        update_task(self.data, "T-1", status="ready")
        self.assertTrue(task["approval_granted"])

    def test_duplicate_ids_rejected(self):
        add_task(self.data, "T-1", "One")
        with self.assertRaisesRegex(ValueError, "already exists"):
            add_task(self.data, "T-1", "Duplicate")


if __name__ == "__main__":
    unittest.main()
