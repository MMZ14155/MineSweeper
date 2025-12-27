cmake_minimum_required(VERSION 3.30)
project(MineSweeper)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 添加 SDL3 库
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/SDL-main" EXCLUDE_FROM_ALL)
link_libraries(SDL3::SDL3)

add_executable(MineSweeper
        src/main.cpp
        src/HomePage.cpp
        src/GameLevel.cpp
)

# 复制 SDL3 库文件
add_custom_command(TARGET MineSweeper POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:SDL3::SDL3>
        $<TARGET_FILE_DIR:MineSweeper>
)