#pragma once
#include <iostream>
#include "memory/memory_reader.hpp"

namespace player {
    inline int GetPlayerHealth() {
        return MemoryReader::readDynamic<int>(0x0, {});
    }
}