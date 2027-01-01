cmake_minimum_required(VERSION 3.20)

project(asterix_cpp LANGUAGES CXX)

if(MSVC)
    add_compile_options(/W4 /WX)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "^(AppleClang|Clang|GNU)$")
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
else()
    message(WARNING "Warnings-as-errors flags are not configured for ${CMAKE_CXX_COMPILER_ID}")
endif()

file(GLOB ASTERIX_LIBRARY_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/cat034/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/cat034/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/cat034/data_items/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/cat034/data_items/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/cat048/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/cat048/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/cat048/data_items/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/cat048/data_items/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/cat_common/data_items/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/cat_common/data_items/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/core/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/core/*.h"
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
