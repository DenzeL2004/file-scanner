find_package(GTest REQUIRED)

add_executable(file-scanner-tests
    scanner_test.cpp
    file_indexer_test.cpp
)

target_link_libraries(file-scanner-tests PRIVATE
    file-scanner-core
    GTest::gtest_main
)

target_compile_definitions(file-scanner-tests PRIVATE
    TEST_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data"
)

include(GoogleTest)
gtest_discover_tests(file-scanner-tests)
