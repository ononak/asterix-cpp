find_package(GTest REQUIRED)
include(GoogleTest)

add_executable(decode_utils_tests TestDecodeUtils.cpp)
set_target_properties(decode_utils_tests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin"
)
target_link_libraries(decode_utils_tests PRIVATE asterix_cpp GTest::gtest_main)
gtest_discover_tests(decode_utils_tests)

add_executable(stream_reader_tests TestAsterixStreamReader.cpp)
set_target_properties(stream_reader_tests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin"
)
target_link_libraries(stream_reader_tests PRIVATE asterix_cpp GTest::gtest_main)
gtest_discover_tests(stream_reader_tests)

file(GLOB DATA_ITEM_DECODER_TEST_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/cat034/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/cat048/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/cat_common/*.cpp"
)
add_executable(data_item_decoder_tests ${DATA_ITEM_DECODER_TEST_FILES})
set_target_properties(data_item_decoder_tests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin"
)
target_link_libraries(data_item_decoder_tests PRIVATE asterix_cpp GTest::gtest_main)
gtest_discover_tests(data_item_decoder_tests)
