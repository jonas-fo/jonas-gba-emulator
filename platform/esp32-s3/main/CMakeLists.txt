idf_component_register(
    SRCS "main.cpp"
    INCLUDE_DIRS "."
)

add_subdirectory(
    ../../../core
    ${CMAKE_CURRENT_BINARY_DIR}/gba_core
)

target_link_libraries(${COMPONENT_LIB} PRIVATE
    gba_core
)