#include <cstdio>
#include "cpu.hpp"

extern "C" void app_main() {
    CPU cpu;

    std::printf("PC: 0x%08lx\n",
                static_cast<unsigned long>(cpu.getPC()));
}