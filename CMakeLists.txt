cmake_minimum_required(VERSION 3.20)

project(ShadowFight)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_BUILD_TYPE Debug)

find_package(OpenGL REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(assimp CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)

file(GLOB_RECURSE ANIMATION_SOURCES
    "${CMAKE_SOURCE_DIR}/src/animation/*.cpp"
)

file(GLOB_RECURSE RENDERER_SOURCES
    "${CMAKE_SOURCE_DIR}/src/renderer/*.cpp"
)

add_executable(ShadowFight
    src/main.cpp
    src/gl.c
    src/PlayerState.cpp
    src/PlayerStateHandlers.cpp
    src/CharacterAnimation.cpp
    src/Game.cpp
    src/AttackDefenseMap.cpp
    src/AttackSystem.cpp
    src/Player.cpp
    src/HitCapsule.cpp
    ${ANIMATION_SOURCES}
    ${RENDERER_SOURCES}
)
target_compile_definitions(ShadowFight PRIVATE GLM_ENABLE_EXPERIMENTAL)

target_include_directories(ShadowFight PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party
)

target_link_libraries(ShadowFight PRIVATE
    OpenGL::GL
    glfw
    assimp::assimp
    glm::glm
)

install(TARGETS ShadowFight
    RUNTIME DESTINATION bin
)

install(DIRECTORY assets/
    DESTINATION bin/assets
)

install(DIRECTORY shaders/
    DESTINATION bin/shaders
)