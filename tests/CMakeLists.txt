include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.15.2
)

FetchContent_MakeAvailable(googletest)

add_executable(lab2_tests tests.cpp)

target_link_libraries(lab2_tests PRIVATE
    histogram
    dictionary
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(lab2_tests)