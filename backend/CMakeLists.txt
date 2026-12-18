cmake_minimum_required(VERSION 3.16)
project(SocialNetworkAnalyzerBackend LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(
    cpp_httplib
    GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
    GIT_TAG v0.18.0
)
FetchContent_MakeAvailable(cpp_httplib)

add_executable(sna_server
    src/main.cpp
    src/dataset.cpp
    src/binary_search.cpp
    src/benchmark.cpp
    src/api.cpp
)
target_include_directories(sna_server PRIVATE include)
target_link_libraries(sna_server PRIVATE httplib::httplib)

if(WIN32)
    target_link_libraries(sna_server PRIVATE ws2_32)
endif()

add_executable(binary_search_test
    tests/binary_search_test.cpp
    src/dataset.cpp
    src/binary_search.cpp
)
target_include_directories(binary_search_test PRIVATE include)

add_executable(configured_benchmark_test
    tests/configured_benchmark_test.cpp
    src/benchmark.cpp
    src/binary_search.cpp
)
target_include_directories(configured_benchmark_test PRIVATE include)

enable_testing()
add_test(NAME binary_search_test COMMAND binary_search_test)
add_test(NAME configured_benchmark_test COMMAND configured_benchmark_test)
