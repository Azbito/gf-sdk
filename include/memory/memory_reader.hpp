#pragma once
#include <cstdint>
#include <vector>

namespace MemoryReader {
    template <typename T>
    T readStatic(uintptr_t address) {
        return *reinterpret_cast<T*>(address);
    }

    template <typename T>
    T readDynamic(uintptr_t base, const std::vector<uintptr_t>& offsets) {
        uintptr_t addr = base;
        for (size_t i = 0; i < offsets.size(); ++i) {
            addr = *reinterpret_cast<uintptr_t*>(addr);
            addr += offsets[i];
        }
        return *reinterpret_cast<T*>(addr);
    }
}
