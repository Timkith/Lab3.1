add_executable(tests 
    test.cpp
    dynamic_array.cpp
    append.cpp
    prepend.cpp
    concat.cpp
    take.cpp
)

target_include_directories(tests PUBLIC
    .
    ${CMAKE_CURRENT_SOURCE_DIR}/../Containers
    ${CMAKE_CURRENT_SOURCE_DIR}/../Sequences
    ${CMAKE_CURRENT_SOURCE_DIR}/../Utilities
    ${CMAKE_CURRENT_SOURCE_DIR}/../Utilities/Exceptions
)

add_test(NAME tests COMMAND tests)