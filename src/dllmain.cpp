#include <windows.h>
#include <fstream>
#include <vector>
#include <string>
#include "lua.hpp"
#include "dev/debugger.hpp"

static lua_State* L = nullptr;

bool LoadLuaBytecode(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file.is_open()) return false;

    file.seekg(0, std::ios::end);
    size_t size = file.tellg();
    file.seekg(0, std::ios::beg);

    std::vector<char> buffer(size);
    file.read(buffer.data(), size);

    if (luaL_loadbuffer(L, buffer.data(), buffer.size(), path.c_str()) != LUA_OK) return false;
    return lua_pcall(L, 0, 0, 0) == LUA_OK;
}

extern "C" __declspec(dllexport) bool RunLua(const char* path) {
    if (!L) return false;
    return LoadLuaBytecode(path);
}

BOOL APIENTRY DllMain(HMODULE, DWORD reason, LPVOID) {
    switch (reason) {
        case DLL_PROCESS_ATTACH:
            L = luaL_newstate();
            luaL_openlibs(L);

            Debugger::Register(L);

            LoadLuaBytecode("script.luac");
            break;

        case DLL_PROCESS_DETACH:
            if (L) lua_close(L);
            break;
    }
    return TRUE;
}
