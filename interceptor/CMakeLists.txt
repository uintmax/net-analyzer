find_package(minhook CONFIG REQUIRED)

add_library(interceptor_core STATIC
        src/HookManager.cpp
        src/HookManager.h
        src/Hooks.cpp
        src/Hooks.h
        src/EventQueue.h
        src/EventQueue.cpp
        src/EventSender.cpp
        src/EventSender.h
)

target_include_directories(interceptor_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_link_libraries(interceptor_core PUBLIC net_analyzer_protocol PRIVATE minhook::minhook)


add_library(interceptor_module MODULE src/main.cpp)


target_link_libraries(interceptor_module PRIVATE interceptor_core)

if (PACKAGE_TESTS)
    add_executable(interceptor_test tests/HooksTest.cpp)
    target_link_libraries(interceptor_test PRIVATE interceptor_core GTest::gtest_main ws2_32)
    gtest_discover_tests(interceptor_test PROPERTIES DISCOVERY_TIMEOUT 60)
endif ()
