cmake_minimum_required(VERSION 3.16)

project(dirdiff VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(dirdiff_lib
    src/sha256.cpp
    src/dirdiff.cpp
)
target_include_directories(dirdiff_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(dirdiff src/main.cpp)
target_link_libraries(dirdiff PRIVATE dirdiff_lib)

enable_testing()
add_executable(dirdiff_tests
    tests/test_sha256.cpp
    tests/test_dirdiff.cpp
)
target_link_libraries(dirdiff_tests PRIVATE dirdiff_lib)
add_test(NAME dirdiff_tests COMMAND dirdiff_tests)
