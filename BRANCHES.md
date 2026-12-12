# Fork branches

`mine` is this fork's default branch and the branch used for personal development and builds.
`master` mirrors `iamwavecut/ninfer-all:master`; it contains no personal changes.

Changes on `mine` are grouped by responsibility into a small number of commits. Corrections to an
existing feature are integrated into its commit instead of accumulating separate patch commits.
Keep upstream history intact. When syncing upstream, update `master`, rebase `mine` on it, and
resolve and verify the personal changes together.

Current personal responsibilities:

- Responses protocol: direct Codex requests, client-executed custom tools, and reasoning replay.
- Build and delivery: checks and Windows artifacts for this fork, with no upstream private cache
  credentials required.

The Responses implementation belongs to NInfer's serving code. Clients connect directly to its
`/v1/responses` endpoint; Router and Sub2 are not runtime dependencies.
