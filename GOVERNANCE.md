# Governance

HD2Core is a small open-source project with a founding maintainer and a second
trusted reviewer. The role roster below names the accountable GitHub accounts.
Access to signing is limited to the protected release environment and remains
subject to SignPath Foundation's own review and role assignment.

## Roles

| Role | Account(s) | Duties |
| --- | --- | --- |
| Maintainer / Author | `@Hornjin` | Merge reviewed changes, maintain the repository, prepare releases. |
| Reviewer | `@Victiyd` | Review pull requests and release changes when not the author; assist with moderation. |
| Approver | `@Hornjin` and `@Victiyd` | Access the protected signing environment; approve a signing request only after reviewing the exact commit, build result, and artifact hash. The release author may not be the sole approver. |

All accounts above must enable multi-factor authentication. Organization
owners must enable required MFA and protect the `main` branch and `v*` tags.
SignPath role assignments are made in the SignPath project and kept in sync
with this roster.

## Decision making and changes

- Day-to-day decisions use lazy consensus in issues/pull requests. Security
  reports are handled privately under `SECURITY.md`.
- Any change to `src/`, build scripts, workflows, dependency pins, policy, or
  this roster requires a pull request and at least one review from someone
  other than the author. A review is not bypassed because CI is green.
- The release author prepares a tag and verifies that the GitHub Actions
  build/test passed. A different Approver then reviews the signing request.
- Removing a person from a privileged role or changing release policy requires
  a reviewed pull request and updates to the relevant GitHub/SignPath
  permissions.
- The founding maintainer commits to keeping the project's OSI-licensed public
  source available, responding in good faith to review requests, and not
  adding a proprietary/commercial dual licence.

## Funding and conflict of interest

HD2Core does not currently accept donations or sell a commercial edition.
Maintainers must disclose relevant conflicts when a release or security
decision could benefit them personally. No project funds or paid signing
service are controlled by the project.

## Contact

Use GitHub issues for public project questions and GitHub private
vulnerability reporting for security matters. The private conduct contact is
`2630185542@qq.com`, as listed in `CODE_OF_CONDUCT.md`. Do not send credentials
or unrelated personal data.
