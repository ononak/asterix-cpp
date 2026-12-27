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

add_executable(data_item_decoder_tests
    decoder/TestCommonDataItemDecoders.cpp
    decoder/TestI048_010.cpp
    decoder/TestI048_020.cpp
    decoder/TestI048_030.cpp
    decoder/TestI048_040.cpp
    decoder/TestI048_050.cpp
    decoder/TestI048_070.cpp
    decoder/TestI048_090.cpp
    decoder/TestI048_140.cpp
    decoder/TestI048_161.cpp
    decoder/TestI048_170.cpp
    decoder/TestI048_200.cpp
)
set_target_properties(data_item_decoder_tests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin"
)
target_link_libraries(data_item_decoder_tests PRIVATE asterix_cpp GTest::gtest_main)
gtest_discover_tests(data_item_decoder_tests)
