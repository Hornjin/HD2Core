"""Offline validation for the self-contained HD2Core Lua 5.1 C module.

The test uses the stock PUC Lua 5.1 runtime embedded in Lupa. It never attaches
to another process and never accesses a game installation.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import pathlib
import tempfile
import time


ROOT = pathlib.Path(__file__).resolve().parents[1]
DEFAULT_DLL = ROOT / "dist" / "hd2core.dll"


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--dll", type=pathlib.Path, default=DEFAULT_DLL)
    parser.add_argument("--report", type=pathlib.Path)
    args = parser.parse_args()

    try:
        from lupa.lua51 import LuaRuntime  # type: ignore
    except ImportError as exc:
        raise SystemExit(
            "Missing test dependency. Run: python -m pip install -r requirements-dev.txt"
        ) from exc

    dll = args.dll.resolve()
    if not dll.is_file():
        raise SystemExit(f"missing DLL: {dll}")

    lua = LuaRuntime(unpack_returned_tuples=True)
    runtime_info = dict(
        lua.eval("{ _VERSION = _VERSION, loadlib = type(package.loadlib) }")
    )
    assert runtime_info["_VERSION"] == "Lua 5.1", runtime_info
    assert runtime_info["loadlib"] == "function", runtime_info

    lua.execute("function load_native(path, sym) return package.loadlib(path, sym) end")
    load = lua.globals().load_native
    loader = load(str(dll), "luaopen_hd2core")
    assert callable(loader), "package.loadlib did not return a Lua function"

    # Standard Lua 5.1 convention: call the loader with no arguments; it leaves
    # the module table on the Lua stack, which Lupa returns to Python.
    mod = loader()
    assert mod is not None, "luaopen_hd2core returned nothing"
    assert mod["version"]() == "hd2core/0.1.0"
    assert mod["info"]()["lua_abi"] == "Lua 5.1"
    info = dict(mod["info"]())
    assert info["name"] == "hd2core"
    assert info["lua_abi"] == "Lua 5.1"
    assert info["lua_impl"].startswith("Lua 5.1.5")
    assert int(info["state_top"]) >= 0

    # Verify returned table fields, sequencing, and elapsed accounting.
    hb1 = mod["heartbeat"]()
    time.sleep(0.08)
    hb2 = mod["heartbeat"]()
    assert int(hb1["seq"]) == 1, hb1
    assert int(hb2["seq"]) == 2, hb2
    assert int(hb2["uptime_ms"]) >= int(hb1["uptime_ms"])
    assert int(hb2["delta_ms"]) >= 50, (hb2, hb1)
    assert int(hb1["pid"]) > 0 and hb1["pid"] == hb2["pid"]
    assert hb1["module"] == "hd2core/0.1.0"
    assert hb2["module"] == "hd2core/0.1.0"

    with tempfile.TemporaryDirectory(prefix="hd2core-test-") as tmp:
        log = pathlib.Path(tmp) / "offline_heartbeat.log"
        result = mod["append_log"](str(log), "OFFLINE_BOOT ok from Lupa Lua 5.1\r\n")
        assert result is True, result
        result = mod["log_heartbeat"](str(log), "offline smoke test")
        assert result is True, result

        # Logging errors must be surfaced, not silently swallowed.
        bad_dir = pathlib.Path(tmp) / "missing" / "child"
        bad = mod["append_log"](str(bad_dir / "x.log"), "x")
        assert isinstance(bad, tuple) and bad[0] is None and int(bad[1]) != 0, bad

        text = log.read_text(encoding="utf-8")
        lines = text.splitlines()
        assert lines[0] == "OFFLINE_BOOT ok from Lupa Lua 5.1", lines
        # Two direct heartbeat() calls preceded log_heartbeat(), so seq=3.
        assert "HD2CORE_HEARTBEAT seq=3 " in text, text
        assert "note=offline smoke test" in text, text
        assert "module=hd2core/0.1.0" in text, text

    report = {
        "status": "PASS",
        "runtime": runtime_info,
        "dll": str(dll),
        "dll_size": dll.stat().st_size,
        "dll_sha256": hashlib.sha256(dll.read_bytes()).hexdigest(),
        "exports_requested": "luaopen_hd2core via package.loadlib",
        "module_info": info,
        "heartbeat_1": dict(hb1),
        "heartbeat_2": dict(hb2),
        "log": "temporary directory removed after test",
    }
    if args.report is not None:
        args.report.parent.mkdir(parents=True, exist_ok=True)
        args.report.write_text(json.dumps(report, indent=2), encoding="utf-8")
    print(json.dumps(report, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
