# Pull request review gate

Every pull request receives a deterministic static review report. The workflow uses read-only repository and pull-request permissions and checks out the proposed commit without persisting Git credentials.

The report lists changed paths, flags GitHub workflow files and sensitive runtime configuration for explicit maintainer review, and scans the diff for common credential/private-key patterns. It always marks the decision as review_required, even when no static warning is found.

This is a lightweight warning system, not a security guarantee. Pattern scans can miss secrets and can produce false positives. Review the complete diff and test evidence before approving. No automatic approval, write permission, branch update, or merge is performed.

The workflow uploads JSON and Markdown reports as an Actions artifact and places the Markdown summary in the workflow run. It does not connect an AI agent or Unreal runner.
