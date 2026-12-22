# Security policy

## Supported versions

HD2Core has no production release yet. Until v0.1.0 is approved and published,
no version is supported for deployment. After publication, security fixes
apply to the latest signed release and, where practical, the preceding minor
release.

## Reporting a vulnerability

Do not open a public issue for a suspected vulnerability, leaked secret, or
supply-chain problem. Use GitHub's **Report a vulnerability** private
vulnerability reporting form on this repository once it is published. If that
form is temporarily unavailable, contact the maintainers privately through
the GitHub accounts listed in `GOVERNANCE.md` and ask for a private channel
before sending details.

Please include the affected version and SHA-256, the observed behavior, and a
minimal reproduction if possible. Do not include game memory dumps, game
binaries, anti-cheat bypass techniques, or other people's personal data.

The maintainers will acknowledge a complete private report as soon as
practical, investigate it, and coordinate disclosure. Please allow time for a
fix and signed replacement before public disclosure.

## Out of scope

Reports that ask the project to bypass Easy Anti-Cheat, GameGuard, or any other
access control are not accepted. HD2Core 0.1.0 is not designed or authorized
to interact with those systems. General questions about third-party software
should be directed to that software's maintainers.

## Supply chain

- Release signing is performed only through the reviewed pipeline described
  in `CODE_SIGNING_POLICY.md`.
- GitHub Actions are pinned to full commit SHAs.
- Unexpected signing activity, a mismatched signer, or a signature failure
  should be reported immediately and the affected artifact must not be used.
