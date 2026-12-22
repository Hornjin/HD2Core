# Privacy policy

Effective date: 2026-12-22

HD2Core is a local, open-source Windows DLL project. It has no developer-run
server, user accounts, advertising, analytics, crash uploader, or telemetry.
The module does not transmit data to the maintainers or to any third party.

## Data handled by the DLL

When a host explicitly calls `core.info()`, `core.heartbeat()`, or
`core.log_heartbeat()`, the module reads basic process-local values (module
version, process ID, a monotonic uptime counter, and Lua stack depth). These
values are returned only to the calling process. The module creates no log
file unless the host explicitly calls `append_log` or `log_heartbeat` with a
file path. Text written to such a file remains on the user's machine under the
host's control.

## Repository and communications

The source code is hosted on GitHub. Visiting the repository, opening issues,
submitting pull requests, or using GitHub's private vulnerability reporting
is governed by GitHub's own privacy statement and terms. Information you
choose to post publicly is public; do not post credentials, personal data, or
proprietary material. Maintainers use information you send only to respond to
your request, moderate the project, and maintain the security of the project.

## Signing metadata

GitHub Actions and SignPath process the source commit, workflow metadata, and
unsigned build artifact needed to build and sign a release. Signing records may
include repository identity, commit SHA, artifact hashes, and approver
identity. These records serve supply-chain integrity and audit purposes. The
private signing key is held by SignPath Foundation, not by this project.

## Retention and requests

Public repository history is retained by GitHub according to its policies.
Maintainers retain private reports only as long as needed to resolve them.
Questions or requests about data handled by this project can be raised by
opening an issue in the repository without including sensitive details.
