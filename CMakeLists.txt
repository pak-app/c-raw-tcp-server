cmake_minimum_required(VERSION 3.21)

project(c_raw_tcp_server C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Output directory for executables
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# Include directories
include_directories(include)

# ============================================
# Main executable (server)
# ============================================
set(SERVER_SOURCES
    src/main.c
    src/tcp.c
)

add_executable(server ${SERVER_SOURCES})

if (CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(server PRIVATE -Wall -Wextra -Wshadow -Wstrict-prototypes)
endif()

# ============================================
# Test executable (optional)
# ============================================
option(BUILD_TESTS "Build test executable" OFF)

if(BUILD_TESTS)
    enable_testing()

    set(TEST_SOURCES
        tests/test_framework.c
        tests/tcp_server_tests.c
    )

    add_executable(tests ${TEST_SOURCES})

    if (CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(tests PRIVATE -Wall -Wextra -Wshadow)
    endif()

    add_test(NAME tcp_server_tests COMMAND tests)
endif()