cmake_minimum_required(VERSION 3.20)

project(asterix_cpp LANGUAGES CXX)

file(GLOB ASTERIX_LIBRARY_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/cat048/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/cat048/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/core/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/core/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/decoder/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/decoder/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/model/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/model/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/utils/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/utils/*.h"
)
add_library(asterix_cpp ${ASTERIX_LIBRARY_FILES}
    core/Utils.h)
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
