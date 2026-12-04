add_library(gba_core STATIC
    cpu.cpp
)

target_include_directories(gba_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(gba_core PUBLIC cxx_std_17)