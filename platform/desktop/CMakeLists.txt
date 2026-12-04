add_executable(gba_desktop
    main.cpp
)

target_link_libraries(gba_desktop PRIVATE
    gba_core
)