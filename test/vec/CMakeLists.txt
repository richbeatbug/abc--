add_executable(vec_modern_test vec_modern_test.cc)

target_link_libraries(vec_modern_test
    gtest_main
    libabc
)

gtest_discover_tests(vec_modern_test
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)