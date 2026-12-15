cmake_minimum_required(VERSION 3.16)
project(3sem_lab2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_library(containers INTERFACE)
target_include_directories(containers INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/containers
)

add_library(BST INTERFACE)
target_include_directories(BST INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/BST
)
target_link_libraries(BST INTERFACE containers)

add_subdirectory(dictionary)
add_subdirectory(src)
add_subdirectory(gui)

add_executable(3sem_lab2 main.cpp)
target_link_libraries(3sem_lab2 PRIVATE gui)

enable_testing()
add_subdirectory(tests)