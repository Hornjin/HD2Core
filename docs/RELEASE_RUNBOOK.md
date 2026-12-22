# Release and SignPath runbook

This runbook is for the maintainers after the repository is published and
SignPath Foundation onboarding is complete. Never paste secret values into an
issue, commit, workflow file, or chat.

## One-time repository setup

1. Publish this directory as a public GitHub repository with `main` as the
   protected default branch. Do not push any excluded research directory.
2. Keep the real accounts and contact in `GOVERNANCE.md`,
   `CODE_SIGNING_POLICY.md`, and `CODE_OF_CONDUCT.md` current. Ensure every
   privileged account has MFA enabled, and enable private vulnerability
   reporting, secret scanning, and push protection in repository settings.
3. Protect `main`: require pull requests and at least one review, dismiss stale
   approvals, block force pushes/deletions, and require the CI check. Restrict
   who can push `v*` tags.
4. Invite `@Victiyd` with the access needed for review and create an Actions
   environment named `signpath-release` with `@Victiyd` as a required reviewer
   (a non-author Approver). Restrict deployment branches/tags to protected
   tags. This is the GitHub-side manual approval gate.
5. After SignPath creates the project, set repository **variables** (not
   secrets): `SIGNPATH_ORGANIZATION_ID`, `SIGNPATH_PROJECT_SLUG`,
   `SIGNPATH_SIGNING_POLICY_SLUG`, and
   `SIGNPATH_ARTIFACT_CONFIGURATION_SLUG`. Add the restricted SignPath API
   token as encrypted secret `SIGNPATH_API_TOKEN`.
6. Configure SignPath's artifact configuration so the only signed file is
   `hd2core.dll` from the uploaded artifact. Keep the SignPath signing policy
   manual so each request needs approval. Confirm GitHub origin metadata is
   required by the trusted build policy and that the metadata checks match the
   DLL `VERSIONINFO`.
7. Enable branch/tag rules before allowing any real signing request.

## Producing a release

1. Merge reviewed changes to `main`. Confirm CI is green and record the
   commit SHA.
2. Create and push tag `v0.1.0` on that commit. The tag starts the
   `Signed release` workflow.
3. The `build` job verifies that the tag is contained in `origin/main`, builds
   with the pinned Zig archive, runs tests, and uploads the unsigned DLL plus
   test evidence as separate artifacts.
4. An Approver reviews the workflow run, commit SHA, version, test evidence,
   and unsigned artifact digest, then approves the pending SignPath signing
   request. Signing does not proceed merely because the tag was pushed.
5. The `sign` job retrieves the signed DLL. The `publish` job refuses to
   proceed if Windows reports anything other than `Valid` Authenticode status,
   writes `hd2core.dll.sha256`, and publishes only the signed DLL and checksum
   to the GitHub Release.
6. Download the published files on a Windows machine and follow
   `CODE_SIGNING_POLICY.md` → Verification. Record the signing-request URL
   and artifact digests in the release notes.

If any step fails, do not upload an unsigned or locally signed replacement.
Fix the pipeline or configuration, then use a new version/tag and a new
signing request.

## Workflow notes

- Both workflows pin GitHub Actions to full commit SHAs resolved from the
  upstream tags on 2026-12-22. Dependabot or a reviewed manual update may
  advance them; never replace a pin with a floating tag.
- The release-signing workflow is a template until the SignPath project
  variables exist. It will fail before publishing anything if they are absent.
- SignPath's GitHub integration is designed to receive origin metadata from
  GitHub rather than an artifact self-attestation. Do not add a step that
  rewrites the artifact or bypasses the configured SignPath policy.
- This runbook does not assert that EAC or any game accepts the resulting
  signature. Test that only within the game's permitted rules and never
  disable anti-cheat or security controls.
