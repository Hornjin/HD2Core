# HD2Core

**Status: public pre-release signing candidate (v0.1.0).** The source is public
and SignPath Foundation onboarding is in progress. The DLL is not yet signed,
has not been reviewed by SignPath, and has not been validated inside
Helldivers 2 or alongside any game anti-cheat.

HD2Core is a small, self-contained **Lua 5.1.5 diagnostic C module for Windows
x64**. A host program passes its Lua state to the standard `luaopen_hd2core`
entry point. The module provides a version/info call, a monotonic in-process
heartbeat counter, and explicit local diagnostic-file logging.

It is deliberately **not** a game mod, memory reader, injector, network tool, or
anti-cheat bypass. The initial public release is only the self-contained module
and its build/test tooling. It contains no game code, game SDK, third-party mod
loader code, or reverse-engineered offsets.

## What this repository contains

| Path | Purpose |
| --- | --- |
| `src/hd2core.c` | The complete native module (MIT). |
| `src/hd2core.rc.in` | Windows version metadata template used by the build. |
| `third_party/lua-5.1.5/` | Unmodified Lua 5.1.5 C sources and licence. |
| `scripts/build.ps1` | Offline Windows PowerShell 5.1 build with Zig 0.14.1. |
| `tests/offline_test.py` | Isolated test using stock Lua 5.1 via Lupa. |
| `.github/workflows/ci.yml` | Reproducible build and test on GitHub Actions. |
| `.github/workflows/release.yml` | Protected release-signing pipeline template. |
| `docs/BUILD_VERIFICATION.md` | Recorded local build and test evidence. |

## Module API

The module bundles its own Lua 5.1.5 C API, so it does not need to link to a
particular host Lua binary. A standard Lua 5.1 host loads it with:

```lua
local load = package.loadlib("C:\\path\\to\\hd2core.dll", "luaopen_hd2core")
local core = load()
```

Calling `load()` with no arguments leaves the module table on the Lua stack,
following the usual Lua 5.1 loader convention. The exported functions are:

| Function | Result |
| --- | --- |
| `core.version()` | `"hd2core/0.1.0"`. |
| `core.info()` | Table with module name/version, Lua ABI/implementation, current process ID, and stack depth. |
| `core.heartbeat()` | Table with `seq`, `uptime_ms`, `delta_ms`, `pid`, and `module`. `seq` starts at 1 and increases on each call. |
| `core.append_log(path, text)` | Appends UTF-8 text to the explicitly supplied path. Returns `true` or `nil, errno, message`. |
| `core.log_heartbeat(path, note)` | Takes a heartbeat and appends it to the explicitly supplied path. Returns `true` or `nil, errno, message`. |

See `src/hd2core.c` for the exact signatures and limits. The DLL does not open
sockets, create threads, inject input, enumerate processes, or read/modify game
memory. `append_log` writes only where the caller explicitly asks it to write.

## Build and test

Prerequisites on Windows: PowerShell 5.1+, Python 3 with `pip`, and Zig 0.14.1
available locally. The build pins and checks the Zig version. Once Zig is
installed, no network access is required to compile or test.

```powershell
python -m pip install -r requirements-dev.txt
./scripts/build.ps1 -Version 0.1.0 -Zig C:\path\to\zig.exe
python tests/offline_test.py --dll dist\hd2core.dll --report offline_test.json
```

The build produces `dist\hd2core.dll` and prints its SHA-256. The test loads
that DLL into an ordinary Lua 5.1 runtime via `package.loadlib`, exercises all
exports, checks heartbeat sequencing, writes to a temporary log, and checks
error propagation. It never attaches to another process.

The reproducible environment is pinned in `.github/workflows/ci.yml`: Zig
0.14.1 from ziglang.org verified by SHA-256, Python 3.12, and `lupa==2.9`.

## Security and scope

Please do not submit game dumps, proprietary SDKs, credentials, or
reverse-engineered offsets to this repository. The only accepted scope is the
documented, self-contained diagnostic module. See `SECURITY.md` and
`CONTRIBUTING.md`.

HD2Core is an independent community project. It is not affiliated with,
sponsored by, or endorsed by Arrowhead Game Studios, Sony Interactive
Entertainment, or the maintainers of any third-party mod loader. Product names
are used only for identification.

## Licensing and code signing

HD2Core is released under the MIT License (see `LICENSE`). Lua 5.1.5 is also
MIT-licensed; its original notice is in `third_party/lua-5.1.5/COPYRIGHT` and
summarized in `THIRD_PARTY_NOTICES.md`.

Signed Windows release artifacts will be produced only by the reviewed GitHub
Actions pipeline, following manual approval. No maintainer holds a code-signing
private key in this repository or in GitHub secrets.

Free code signing provided by [SignPath.io](https://signpath.io), certificate
by [SignPath Foundation](https://signpath.org).

See `CODE_SIGNING_POLICY.md` for scope, roles, approval requirements, and
verification instructions.
