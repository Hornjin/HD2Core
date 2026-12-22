# Build verification record — v0.1.0 candidate

Date: 2026-12-22

This is a record of the local pre-signing build, not a claim of code signing,
SignPath approval, game compatibility, or anti-cheat acceptance.

## Environment

- Windows host, PowerShell 5.1
- Zig 0.14.1 (`zig cc` and `zig rc`), official Windows x64 distribution
- CPython test runtime with `lupa==2.9`
- Stock Lua 5.1.5 sources bundled unchanged in `third_party/lua-5.1.5/`

## Reproducible offline build

`scripts/build.ps1 -Version 0.1.0 -Zig <zig.exe>` compiled `src/hd2core.c`,
the unmodified Lua 5.1.5 library sources (excluding the standalone
interpreter and bytecode tools), and the generated Windows `VERSIONINFO`
resource into `hd2core.dll`.

Two independent invocations produced:

| Output | SHA-256 |
| --- | --- |
| `artifacts/build1/hd2core.dll` | `27ca81a30eb5cb2ddb9e58b9290099bbbbc93792148339ee5e82d8ecfe70655a` |
| `artifacts/build2/hd2core.dll` | `27ca81a30eb5cb2ddb9e58b9290099bbbbc93792148339ee5e82d8ecfe70655a` |

The files were byte-identical. Size: 200,192 bytes. A third build from a
clean extraction of the public-source staging archive produced the same
SHA-256 and passed the test. These local artifacts are intentionally excluded
from the Git repository. The expected hash can differ for a different Zig
version; the release pipeline pins Zig 0.14.1 and logs the hash of every
build.

The build emitted one warning from the unmodified Lua 5.1.5 source
(`lauxlib.c:577`, empty loop body). No Lua source was edited to silence it.

## Module metadata

Reading the local candidate with Windows `VersionInfo` returned:

| Field | Value |
| --- | --- |
| `FileDescription` | `HD2Core - self-contained Lua 5.1 diagnostics module` |
| `CompanyName` | `HD2Core contributors` |
| `ProductName` | `HD2Core` |
| `FileVersion` | `0.1.0.0` |
| `ProductVersion` | `0.1.0.0` |
| `OriginalFilename` | `hd2core.dll` |
| `InternalName` | `hd2core` |
| `LegalCopyright` | `Copyright (c) 2026 HD2Core contributors` |

`Get-AuthenticodeSignature` on this local candidate returned `NotSigned`, as
expected before SignPath onboarding and approval.

## Automated test result

`tests/offline_test.py --dll artifacts/build1/hd2core.dll` ran in CPython with
an isolated, stock PUC Lua 5.1 runtime supplied by Lupa. It verified:

- `_VERSION == "Lua 5.1"` and `package.loadlib` is available;
- `luaopen_hd2core` loads through `package.loadlib` and returns the module
  table on the Lua stack;
- `version()` returns `hd2core/0.1.0`;
- `info()` reports `self_contained = yes: bundled Lua 5.1.5 C API`,
  `lua_abi = Lua 5.1`, and `lua_impl = Lua 5.1.5`;
- consecutive `heartbeat()` calls return `seq` 1 then 2, with monotonic
  `uptime_ms` and non-negative `delta_ms` (78 ms measured over an 80 ms sleep);
- `append_log` and `log_heartbeat` append the expected lines to a temporary
  log file, including the process-local module version and heartbeat;
- writing to a missing directory returns `nil, errno, message` instead of
  being silently ignored.

Result: `PASS`. The test process never attached to a game, injected code, or
opened a network connection. The signed-release workflow still needs to be
exercised after SignPath Foundation onboarding supplies project identifiers.

The PowerShell build also treats compiler warnings as non-fatal while still
failing on the actual compiler exit code, which matters on Windows PowerShell
5.1 where native stderr can otherwise become a terminating error. Workflow
files passed local `actionlint` 1.7.7 validation; the hosted signing job has
not run because no SignPath project credentials exist yet.
