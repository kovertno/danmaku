cmake_minimum_required(VERSION 3.21)
project(danmaku LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(cmake/Dependencies.cmake)

add_library(engine STATIC
    "engine/core/Window.cpp"
    "engine/core/InputManager.cpp"
    "engine/render/Renderer.cpp"
    "engine/render/QuadRenderer.cpp"
    "engine/render/Shader.cpp"
)
target_include_directories(engine PUBLIC ${CMAKE_SOURCE_DIR}/engine)
target_link_libraries(engine PUBLIC glfw glm::glm glad)

add_executable(danmaku
   "game/main.cpp"
   "game/Game.cpp"
   "game/characters/Character.cpp"
   "game/characters/Reimu.cpp"
)
target_include_directories(danmaku PRIVATE ${CMAKE_SOURCE_DIR}/game)
target_link_libraries(danmaku PRIVATE engine)

# copy shaders and assets next to the exe after every build
add_custom_command(TARGET danmaku POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/shaders $<TARGET_FILE_DIR:danmaku>/shaders
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:danmaku>/assets
)