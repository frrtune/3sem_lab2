add_library(histogram STATIC
    age_group.cpp
    group_statistics.cpp
    age_histogram.cpp
    person_generator.cpp
    benchmark.cpp
)

target_include_directories(histogram PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(histogram PUBLIC
    dictionary
    BST
    containers
)