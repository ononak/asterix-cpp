cmake_minimum_required(VERSION 3.20)

project(asterix_cpp LANGUAGES CXX)

add_library(asterix_cpp
    core/AsterixStreamReader.cpp
    decoder/DataItem048010Decoder.cpp
)
set_target_properties(asterix_cpp PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin"
)
target_include_directories(asterix_cpp PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)
target_compile_features(asterix_cpp PUBLIC cxx_std_20)

include(CTest)

if(BUILD_TESTING)
    add_subdirectory(test)
endif()
