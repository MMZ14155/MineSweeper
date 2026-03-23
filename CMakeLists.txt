cmake_minimum_required(VERSION 3.30)
project(MineSweeper)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 添加 SDL3 库
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/SDL-main" EXCLUDE_FROM_ALL)
link_libraries(SDL3::SDL3)

file(GLOB_RECURSE CORE_SOURCES src/Core/*.cpp)
file(GLOB_RECURSE GAME_SOURCES src/Game/*.cpp)
file(GLOB_RECURSE UI_SOURCES src/UI/*.cpp)
file(GLOB_RECURSE UTILS_SOURCES src/Utils/*.cpp)

add_executable(MineSweeper
        src/main.cpp
        ${CORE_SOURCES}
        ${GAME_SOURCES}
        ${UI_SOURCES}
        ${UTILS_SOURCES}
)

target_include_directories(MineSweeper PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

#file(COPY config/game_config.json DESTINATION ${CMAKE_BINARY_DIR}/config)

if(WIN32)
    if(CMAKE_BUILD_TYPE STREQUAL "Release")
        target_link_options(MineSweeper PRIVATE -mwindows)
    endif()
endif()

# 复制 SDL3 库文件
add_custom_command(TARGET MineSweeper POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:SDL3::SDL3>
        $<TARGET_FILE_DIR:MineSweeper>
)