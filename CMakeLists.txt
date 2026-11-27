cmake_minimum_required(VERSION 3.21)
project(danmaku LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(cmake/Dependencies.cmake)

add_executable(danmaku
    game/main.cpp
)

target_link_libraries(danmaku PRIVATE glfw glm::glm glad)

# copy shaders and assets next to the exe after every build
add_custom_command(TARGET danmaku POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/shaders $<TARGET_FILE_DIR:danmaku>/shaders
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:danmaku>/assets
)