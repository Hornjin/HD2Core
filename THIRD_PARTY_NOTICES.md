# Third-party notices

## Lua 5.1.5

HD2Core bundles unmodified Lua 5.1.5 C source files under
`third_party/lua-5.1.5/`. Lua is Copyright (c) 1994-2012 Lua.org, PUC-Rio and
is distributed under the MIT License. The upstream `COPYRIGHT` file is included
verbatim at `third_party/lua-5.1.5/COPYRIGHT`; `README` is also included.

Upstream Lua 5.1.5 source archive SHA-256:
`2640fc56a795f29d28ef15e13c34a47e223960b0240e8cb0a82d9b0738695333`.

## Build and test tools (not redistributed)

The build uses Zig 0.14.1 as a compiler/resource compiler/linker. Zig is not
included in this repository or in the release DLL. The test suite uses Lupa
2.9 to embed a stock Lua 5.1 runtime. Lupa is a test-only dependency and is not
included in the release DLL.

## Artifacts excluded from the public source repository

To keep the public repository focused on the reviewed module, it does not
include third-party mod loaders, game files, reverse-engineering notes,
research downloads, or the maintainer's earlier prototype bridge binaries.
