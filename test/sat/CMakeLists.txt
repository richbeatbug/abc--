add_executable(sat_modern_test sat_modern_test.cc)

target_link_libraries(sat_modern_test
    gtest_main
    libabc
)

gtest_discover_tests(sat_modern_test
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)