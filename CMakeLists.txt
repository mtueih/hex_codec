cmake_minimum_required(VERSION 3.24)
project(hex_codec VERSION 0.1.0 LANGUAGES C)


if(NOT CMAKE_C_STANDARD)
    set(CMAKE_C_STANDARD 99)
endif()
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)


option(HEX_CODEC_BUILD_CLI "Whether to build CLI tools." ${PROJECT_IS_TOP_LEVEL})


# lib.
set(MAIN_LIB_TARGET_NAME ${PROJECT_NAME})

add_library(${MAIN_LIB_TARGET_NAME} STATIC src/hex_codec.c)
add_library(mtueih::${MAIN_LIB_TARGET_NAME} ALIAS ${MAIN_LIB_TARGET_NAME})

target_include_directories(${MAIN_LIB_TARGET_NAME} PUBLIC include)


# cli.
if(HEX_CODEC_BUILD_CLI)
    add_executable(cli_${PROJECT_NAME} cli/main.c)
    set_target_properties(cli_${PROJECT_NAME} PROPERTIES OUTPUT_NAME ${PROJECT_NAME})

    target_link_libraries(cli_${PROJECT_NAME} PRIVATE ${MAIN_LIB_TARGET_NAME})
endif()
