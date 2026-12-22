# Code signing policy

**Free code signing provided by [SignPath.io](https://signpath.io), certificate
by the [SignPath Foundation](https://signpath.org).**

This policy applies to the HD2Core project. It follows the project's
open-source, reviewed-build model. SignPath Foundation onboarding is in
progress; until onboarding is complete and a signing policy is approved,
artifacts are unsigned.

## Signed products and scope

- **Product:** HD2Core, `hd2core.dll`, Windows x64.
- **Signable artifact:** only `hd2core.dll` built by the release workflow from
  the tagged, reviewed source commit in this repository.
- **Not in scope:** game files, third-party mod loaders, research binaries,
  test executables, installers, scripts, or any related tool maintained
  elsewhere. Signing an HD2Core release does not endorse or sign another
  project's software.
- **No local or self-signed releases:** maintainers do not publish private-key
  material or ask users to trust a manually generated certificate as a
  project release.

The Windows DLL includes product metadata: ProductName `HD2Core`,
OriginalFilename `hd2core.dll`, numeric FileVersion/ProductVersion, and a
fixed FileDescription. The release pipeline passes the same numeric version to
the build and release job.

## Roles and identities

The named GitHub accounts and SignPath role assignments are maintained in
`GOVERNANCE.md`: `@Hornjin` is the founding maintainer and `@Victiyd` is the
second trusted reviewer. All privileged members must use multi-factor
authentication and comply with the separation of duties below.

- **Authors:** maintain committers who can merge reviewed changes.
- **Reviewers:** people who review pull requests and release changes. Changes
  from a non-committer require review before merge.
- **Approvers:** at least one trusted person who is not the author of the
  release being signed. Approvers control the protected signing environment
  and approve each signing request. A single person cannot approve their own
  release.

## Build and approval process

1. Changes are proposed through pull requests, tested by CI, and require
   review before merge to the protected default branch.
2. A maintainer tags a reviewed commit on the protected branch. No binary is
   uploaded from a personal computer.
3. GitHub Actions checks out the tag, downloads Zig 0.14.1 using a pinned
   URL and SHA-256, builds with `scripts/build.ps1`, runs the isolated Lua 5.1
   test, and uploads only the resulting unsigned `hd2core.dll` as the workflow
   artifact.
4. The workflow submits a SignPath signing request using GitHub's OIDC-based
   action integration. A configured protected GitHub environment,
   `signpath-release`, and a designated Approver must approve the request
   before SignPath signs. Origin metadata is supplied by GitHub's trusted
   integration; it is not constructed by a script.
5. After signing, GitHub Actions retrieves the signed artifact, publishes it
   to the tagged GitHub Release with a SHA-256 file, and records the signing
   request ID/link. Only the signed output is a published release binary.

Secrets are never stored in the repository: the SignPath API token is a GitHub
encrypted secret; project, policy, and artifact-configuration identifiers are
repository variables populated after SignPath onboarding. The API token can
submit a request but does not itself hold the code-signing private key.

## Verification

On Windows, after a release has been signed and published:

```powershell
Get-FileHash .\hd2core.dll -Algorithm SHA256
Get-AuthenticodeSignature .\hd2core.dll | Format-List Status,StatusMessage,SignerCertificate,TimeStamperCertificate
```

The SHA-256 must match the GitHub Release checksum file. The Authenticode
status must be `Valid`, the signer must be the identity published in the
release record, and the timestamp must be present. Do not disable signature
verification or trust a self-signed fallback to make a failed check pass.

## Changes and revocation

The policy, role roster, and pipeline are reviewed before each release. Any
changed binary needs a new signing request and approval; an approval is not
reusable for a later build. If a key is suspected compromised, or an
unauthorized artifact appears, maintainers will immediately stop releases,
notify SignPath Foundation through its published support channel, request
certificate revocation where appropriate, and publish a security advisory
with replacement hashes.
