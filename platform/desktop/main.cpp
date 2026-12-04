#include <cstdio>
#include "cpu.hpp"

int main() {
    CPU cpu;

    std::printf("PC: 0x%08lx\n",
                static_cast<unsigned long>(cpu.getPC()));

    return 0;
}