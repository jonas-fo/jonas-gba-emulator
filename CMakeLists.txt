cmake_minimum_required(VERSION 3.22)

project(JonasGBAEmulator
        VERSION 0.1
        LANGUAGES CXX
)

add_subdirectory(core)
add_subdirectory(platform/desktop)