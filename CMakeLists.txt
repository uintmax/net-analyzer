cmake_minimum_required(VERSION 4.0)
set(VCPKG_TARGET_TRIPLET "x64-windows-static")

project(net_analyzer CXX)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_definitions(
        WIN32_LEAN_AND_MEAN
        NOMINMAX
)

option(PACKAGE_TESTS "Build the tests" ON)
if(PACKAGE_TESTS)
    enable_testing()
    find_package(GTest CONFIG REQUIRED)
    include(GoogleTest)
endif()

add_subdirectory(protocol)
add_subdirectory(interceptor)
add_subdirectory(analyzer)