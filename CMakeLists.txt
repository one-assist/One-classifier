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

function(add_classifier_test name)
    add_executable(test_${name} tests/${name}.cpp ${ARGN})
    target_include_directories(test_${name} PRIVATE include)
    add_test(NAME ${name} COMMAND test_${name})
endfunction()

add_classifier_test(tokenizer src/transformer/tokenizer.cpp)
add_classifier_test(vectorizer ${LIB_SOURCES})
add_classifier_test(classifier ${LIB_SOURCES})
add_custom_target(run_tests DEPENDS 
    test_tokenizer 
    test_vectorizer 
    test_classifier
    )

# Execute all tests in sequence and show the result.
add_custom_target(test_verbose
    COMMAND ${CMAKE_CTEST_COMMAND} 
    --test-dir ${CMAKE_BINARY_DIR} 
    --verbose 
    --parallel 1
    DEPENDS run_tests
    USES_TERMINAL
)