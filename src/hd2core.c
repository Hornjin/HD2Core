/*
 * HD2Core 0.1.0 — a self-contained Lua 5.1 C module for Windows.
 *
 * This module deliberately has no dependency on any proprietary mod loader,
 * game runtime, or game ABI. It bundles the MIT-licensed Lua 5.1.5 C API so
 * it can operate on a host Lua 5.1 state passed through the standard
 * package.loadlib ABI.
 *
 * Scope: return values, small heartbeat state, and a diagnostic file append.
 * It does not inspect, read, or modify game memory, open network sockets, or
 * interact with anti-cheat software.
 */
#include <windows.h>
#include <string.h>

#include "lua.h"
#include "lauxlib.h"

#define HD2CORE_VERSION "hd2core/0.1.0"
#define HD2CORE_API __declspec(dllexport)

static unsigned long long g_sequence = 0;
static unsigned long long g_first_tick = 0;
static unsigned long long g_last_tick = 0;

static void set_integer_field(lua_State *L, const char *key,
                              unsigned long long value) {
    lua_pushstring(L, key);
    /* Prototype counters stay well below 2^53, exactly representable by
       Lua 5.1's double-only number type. */
    lua_pushnumber(L, (lua_Number)value);
    lua_settable(L, -3);
}

static void set_string_field(lua_State *L, const char *key, const char *value) {
    lua_pushstring(L, key);
    lua_pushstring(L, value);
    lua_settable(L, -3);
}

/* version() -> string */
static int core_version(lua_State *L) {
    lua_pushliteral(L, HD2CORE_VERSION);
    return 1;
}

/* info() -> table
 * Reports what was compiled into the module, plus the host state's top level.
 * It does not assume any host-provided globals. */
static int core_info(lua_State *L) {
    lua_createtable(L, 0, 7);
    set_string_field(L, "name", "hd2core");
    set_string_field(L, "version", HD2CORE_VERSION);
    set_string_field(L, "lua_abi", LUA_VERSION);
    set_string_field(L, "lua_impl", LUA_RELEASE);
    set_string_field(L, "self_contained", "yes: bundled Lua 5.1.5 C API");
    set_integer_field(L, "state_top", (unsigned long long)lua_gettop(L));
    set_integer_field(L, "process_id", (unsigned long long)GetCurrentProcessId());
    return 1;
}

/* heartbeat() -> table { seq, uptime_ms, delta_ms, pid }
 * Pure accounting.  Does not call game code or read game memory. */
static int core_heartbeat(lua_State *L) {
    unsigned long long now = (unsigned long long)GetTickCount64();
    unsigned long long delta = 0;

    if (g_first_tick == 0) {
        g_first_tick = now;
    }
    if (g_last_tick != 0 && now >= g_last_tick) {
        delta = now - g_last_tick;
    }
    g_last_tick = now;
    g_sequence += 1;

    lua_createtable(L, 0, 5);
    set_integer_field(L, "seq", g_sequence);
    set_integer_field(L, "uptime_ms", now - g_first_tick);
    set_integer_field(L, "delta_ms", delta);
    set_integer_field(L, "pid", (unsigned long long)GetCurrentProcessId());
    set_string_field(L, "module", HD2CORE_VERSION);
    return 1;
}

/* append_log(path, text) -> true | nil, win32_error
 * UTF-8 path and text. Opens in append mode, writes exactly the provided text
 * (the caller supplies any newline), then closes. No global file handles. */
static int core_append_log(lua_State *L) {
    size_t path_len = 0;
    size_t text_len = 0;
    const char *path = luaL_checklstring(L, 1, &path_len);
    const char *text = luaL_checklstring(L, 2, &text_len);
    wchar_t *wide_path = NULL;
    int wide_len = 0;
    HANDLE file = INVALID_HANDLE_VALUE;
    DWORD written = 0;
    DWORD error = 0;

    if (path_len == 0 || path_len > 32767) {
        return luaL_argerror(L, 1, "path length out of range");
    }
    if (text_len > 65536) {
        return luaL_argerror(L, 2, "text exceeds prototype limit of 65536 bytes");
    }
    wide_len = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, path,
                                    (int)path_len, NULL, 0);
    if (wide_len <= 0) {
        lua_pushnil(L);
        lua_pushinteger(L, (lua_Integer)GetLastError());
        return 2;
    }
    wide_path = (wchar_t *)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY,
                                     ((size_t)wide_len + 1) * sizeof(wchar_t));
    if (wide_path == NULL) {
        lua_pushnil(L);
        lua_pushinteger(L, (lua_Integer)ERROR_OUTOFMEMORY);
        return 2;
    }
    MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, path, (int)path_len,
                        wide_path, wide_len);

    file = CreateFileW(wide_path, FILE_APPEND_DATA,
                       FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                       OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    error = GetLastError();
    HeapFree(GetProcessHeap(), 0, wide_path);
    if (file == INVALID_HANDLE_VALUE) {
        lua_pushnil(L);
        lua_pushinteger(L, (lua_Integer)error);
        return 2;
    }

    if (text_len > 0) {
        if (!WriteFile(file, text, (DWORD)text_len, &written, NULL) ||
            written != (DWORD)text_len) {
            error = GetLastError();
            CloseHandle(file);
            lua_pushnil(L);
            lua_pushinteger(L, (lua_Integer)error);
            return 2;
        }
    }
    CloseHandle(file);
    lua_pushboolean(L, 1);
    return 1;
}

/* log_heartbeat(path, note) -> true | nil, win32_error
 * Convenience form that formats one line using the same accounting as
 * heartbeat(); it adds no new native behaviour. */
static int core_log_heartbeat(lua_State *L) {
    const char *path = luaL_checkstring(L, 1);
    const char *note = luaL_optstring(L, 2, "");
    char line[768];
    int length = 0;
    unsigned long long now = (unsigned long long)GetTickCount64();
    unsigned long long delta = 0;

    if (g_first_tick == 0) {
        g_first_tick = now;
    }
    if (g_last_tick != 0 && now >= g_last_tick) {
        delta = now - g_last_tick;
    }
    g_last_tick = now;
    g_sequence += 1;

    length = _snprintf_s(line, sizeof(line), _TRUNCATE,
                         "HD2CORE_HEARTBEAT seq=%llu uptime_ms=%llu "
                         "delta_ms=%llu pid=%lu module=%s note=%s\r\n",
                         g_sequence, now - g_first_tick, delta,
                         (unsigned long)GetCurrentProcessId(),
                         HD2CORE_VERSION, note);
    if (length <= 0) {
        lua_pushnil(L);
        lua_pushinteger(L, (lua_Integer)ERROR_BUFFER_OVERFLOW);
        return 2;
    }
    lua_pushlstring(L, line, (size_t)length);
    lua_replace(L, 2); /* Keep stack: path, formatted-line */
    lua_settop(L, 2);
    return core_append_log(L);
}

static const luaL_Reg hd2core_functions[] = {
    {"version", core_version},
    {"info", core_info},
    {"heartbeat", core_heartbeat},
    {"append_log", core_append_log},
    {"log_heartbeat", core_log_heartbeat},
    {NULL, NULL}
};

/* Standard Lua 5.1 package.loadlib entry point. */
HD2CORE_API int luaopen_hd2core(lua_State *L) {
    luaL_register(L, "hd2core", hd2core_functions);
    return 1;
}

BOOL WINAPI DllMain(HINSTANCE instance, DWORD reason, LPVOID reserved) {
    (void)instance;
    (void)reserved;
    if (reason == DLL_PROCESS_ATTACH) {
        /* Keep the module resident so package.loadlib behaves consistently. */
        DisableThreadLibraryCalls(instance);
    }
    return TRUE;
}
