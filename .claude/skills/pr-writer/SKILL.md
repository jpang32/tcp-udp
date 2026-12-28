---
name: pr-writer
description: Create or refresh reviewer-facing PR titles and descriptions. Use when opening a PR after pushing all changes to Github.
---

# PR Writer

Write the PR body as for the reviewer to understand the work that has been done to enable the feature for this particular branch, in a clear and concise manner.

## Gather

After their work is done, each agent should report the work that was done by them to you, along with key design and implementation details.

Take these details and organize them into a list, ordering it by most relevant information at the top.

"Relevant" information includes that which an engineer would need to know in order to get a technical understanding of the work that was done AND to understand the impact that the work has on the codebase going forward.

## Body Shape

Choose the minimum useful shape:

| Change | Include |
|--------|---------|
| Small or obvious | One concise paragraph without headings. |
| Feature, bug fix, or refactor | Changed behavior and effect; add root cause, unchanged behavior, or non-obvious approach when relevant. |
| Contract or breaking change | Affected API, schema, payload, config, permission, storage, or CLI surface; include compatibility and migration guidance. |
| Operational, visual, or workflow change | User/operator effect, measured impact, failure modes, or flow when useful. |
| Broad, generated, or cross-cutting change | Organizing principle, why the breadth is necessary, and where review should start. |

Default:

```markdown
<What changed and what effect it has.>

<Why the approach, risk, migration, or review focus matters, if not obvious.>
```

For review-feedback updates, describe the resulting PR as a whole rather than
the sequence of revisions.

Create the new PRs as drafts.

## Attribution

The "Body Shape" section, including the default template and the note on
review-feedback updates, is adapted from Sentry's
[pr-writer skill](https://github.com/getsentry/skills/blob/main/skills/pr-writer/SKILL.md).
Copyright 2025 Functional Software, Inc. dba Sentry, licensed under the
[Apache License 2.0](https://www.apache.org/licenses/LICENSE-2.0).
