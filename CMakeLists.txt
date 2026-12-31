cmake_minimum_required(VERSION 3.20)

project(CustomRAM VERSION 0.0.0.1 LANGUAGES CXX)

# Language configuration
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Simulation library
add_library(RAM_CORE STATIC
    src/logic/decoder.cpp
    src/logic/flip_flop.cpp
    src/logic/gates.cpp
    src/logic/latch.cpp
    src/logic/multiplexer.cpp
    src/logic/register.cpp
    src/logic/signals.cpp
)

# Header directories
target_include_directories(RAM_CORE PUBLIC include/)

# Executable
add_executable(RAM src/main.cpp)

# Library linking
target_link_libraries(RAM PRIVATE RAM_CORE)

# Compiler warnings
target_compile_options(RAM PRIVATE -Wall -Wextra -Wpedantic)
target_compile_options(RAM_CORE PRIVATE -Wall -Wextra -Wpedantic)

# Testing
enable_testing()


# SIGNAL TESTING
add_executable(signals_test tests/signals_test.cpp)
target_link_libraries(signals_test PRIVATE RAM_CORE)
add_test(NAME signals_test COMMAND signals_test)

# GATES TESTING
add_executable(gates_test tests/gates_test.cpp)
target_link_libraries(gates_test PRIVATE RAM_CORE)
add_test(NAME gates_test COMMAND gates_test)

# MULTIPLEXER TESTING
add_executable(multiplexer_test tests/multiplexer_test.cpp)
target_link_libraries(multiplexer_test PRIVATE RAM_CORE)
add_test(NAME multiplexer_test COMMAND multiplexer_test)