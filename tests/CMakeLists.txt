add_executable(tests 
    test.cpp
    dynamic_array.cpp
)

target_include_directories(tests PUBLIC
    .
    ${CMAKE_CURRENT_SOURCE_DIR}/../Containers
    ${CMAKE_CURRENT_SOURCE_DIR}/../Sequences
    ${CMAKE_CURRENT_SOURCE_DIR}/../Utilities
    ${CMAKE_CURRENT_SOURCE_DIR}/../Utilities/Exceptions
)

# target_compile_options(tests PRIVATE -coverage)
# target_link_options(tests PRIVATE -coverage)


add_test(NAME tests COMMAND tests)