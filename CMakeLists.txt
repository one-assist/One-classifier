cmake_minimum_required(VERSION 3.16)
project(One-classifier)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(GLOB_RECURSE LIB_SOURCES CONFIGURE_DEPENDS "src/transformer/*.cpp")

enable_testing()

add_executable(
    program 
    src/main.cpp
    ${LIB_SOURCES}
)

target_include_directories(program PUBLIC include)

file(COPY src/dataset DESTINATION ${CMAKE_BINARY_DIR}/src)

#Tests Configuration
file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS "tests/*.cpp")

if(TEST_SOURCES)
    add_executable(run_tests ${TEST_SOURCES} ${LIB_SOURCES})
    target_include_directories(run_tests PUBLIC include)
    
    add_test(NAME UnitTests COMMAND run_tests)
endif()