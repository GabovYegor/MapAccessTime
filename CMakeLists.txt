cmake_minimum_required(VERSION 3.22)
project(BenchmarkMapsAccessTime)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)

FetchContent_Declare(
    benchmark
    GIT_REPOSITORY https://github.com/google/benchmark.git
    GIT_TAG main
)
set(BENCHMARK_ENABLE_TESTING OFF)
FetchContent_MakeAvailable(benchmark)


FetchContent_Declare(
    absl
    GIT_REPOSITORY https://github.com/abseil/abseil-cpp.git
    GIT_TAG master
)
FetchContent_MakeAvailable(absl)

add_executable(BenchmarkMapsAccessTime
    benchmarkMapsAccessTime.cpp
)

target_link_libraries(BenchmarkMapsAccessTime
    PRIVATE
    benchmark::benchmark
    absl::flat_hash_set
    absl::node_hash_map
)
