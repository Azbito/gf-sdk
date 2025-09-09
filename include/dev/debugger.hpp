#pragma once
#include <windows.h>
#include <iostream>
#include "lua.hpp"

class Debugger {
public:
    static bool consoleAllocated;

    static int Alloc(lua_State* L) {
        if (!consoleAllocated) {
            if (AllocConsole()) {
                consoleAllocated = true;

                FILE* fp;
                freopen_s(&fp, "CONOUT$", "w", stdout);
                freopen_s(&fp, "CONOUT$", "w", stderr);

                SetConsoleTitleA("Lua Debugger");
            }
        }
        return 0;
    }

    static void Register(lua_State* L) {
        lua_newtable(L);
        lua_pushcfunction(L, Alloc);
        lua_setfield(L, -2, "Alloc");
        lua_setglobal(L, "Debugger");
    }
};

bool Debugger::consoleAllocated = false;
