cmake_minimum_required(VERSION 3.20)
project(HelloWorldServer VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Find required packages
find_package(Boost 1.75 REQUIRED COMPONENTS system thread coroutine)
find_package(Threads REQUIRED)

# Main server executable
add_executable(hello_server
    src/main.cpp
    src/server.cpp
)

target_include_directories(hello_server PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(hello_server PRIVATE
    Boost::system
    Boost::thread
    Boost::coroutine
    Threads::Threads
)

target_compile_options(hello_server PRIVATE
    -Wall -Wextra -Wpedantic
    -fcoroutines
)

# Enable testing
enable_testing()

# Integration tests
add_executable(integration_tests
    tests/integration_test.cpp
)

target_link_libraries(integration_tests PRIVATE
    Boost::system
    Boost::thread
    Threads::Threads
)

target_compile_options(integration_tests PRIVATE
    -Wall -Wextra -Wpedantic
    -fcoroutines
)

add_test(NAME integration_test COMMAND integration_tests)

# Custom target to run tests
add_custom_target(run_tests
    COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
    DEPENDS integration_tests
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)