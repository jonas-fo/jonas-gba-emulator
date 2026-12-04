#pragma once

#include <cstdint>

class CPU {
public:
    uint32_t getPC() const;

private:
    uint32_t pc = 0;
};