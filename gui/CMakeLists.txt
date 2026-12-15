add_library(gui STATIC
    main_window.cpp
    histogram_widget.cpp
    benchmark_widget.cpp
)

target_include_directories(gui PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(gui PUBLIC
    Qt6::Widgets
    histogram
    dictionary
)