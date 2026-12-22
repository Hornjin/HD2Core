# Contributing to HD2Core

Thank you for helping improve a small, auditable diagnostic module.

## Scope and acceptable contributions

Accepted work includes correctness, documentation, tests, build
reproducibility, and security hardening for the self-contained Lua 5.1 module.
Please open an issue before a large refactor or a new API.

Not accepted: game memory reading/writing, code injection, anti-cheat bypasses,
network interception of a game, proprietary game SDKs/binaries, game asset
extraction, or code copied from another mod loader without a compatible
licence and clear provenance. Do not attach game dumps or reverse-engineered
offsets to issues or pull requests.

## Development workflow

1. Fork the repository and create a focused branch.
2. Keep third-party code unmodified and record its version and licence. New
   dependencies require prior discussion; avoid adding dependencies to the
   release DLL unless strictly necessary.
3. Build and test using `README.md`; include your OS/PowerShell/Zig versions
   and observed SHA-256 in the pull request.
4. Update tests and documentation with behavior changes. The 0.1.x API is
   intended to remain small.
5. Open a pull request describing the purpose, behavior change, and evidence.

By contributing, you certify that you authored the contribution or have the
right to submit it under the repository's MIT License, and you agree to the
Developer Certificate of Origin 1.1. Sign off commits with `git commit -s`.

All commits are reviewed. Non-committer changes require review before merge.
Release signing is separate from pull-request approval; see
`CODE_SIGNING_POLICY.md`.

## Reporting bugs and security issues

Use public issues for non-sensitive bugs. Follow `SECURITY.md` for suspected
vulnerabilities. Be respectful and follow `CODE_OF_CONDUCT.md`.
