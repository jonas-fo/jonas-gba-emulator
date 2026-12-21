idf_component_register(
    SRCS "main.cpp" "spi_driver.cpp" "gc0a01a_driver.cpp"
    INCLUDE_DIRS "."
)

add_subdirectory(
    ../../../core
    ${CMAKE_CURRENT_BINARY_DIR}/gba_core
)

target_link_libraries(${COMPONENT_LIB} PRIVATE
    gba_core
)