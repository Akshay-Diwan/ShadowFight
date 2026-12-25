#pragma once
#include <GLFW/glfw3.h>
#include <array>

enum class PlayerInputSet
{
    Player1,
    Player2
};

enum class InputAction
{
    Up,
    Down,
    Left,
    Right,
    Punch,
    Kick
};

using KeySet = std::array<int, 6>;

constexpr KeySet PLAYER_1_KEYS =
{
    GLFW_KEY_W,
    GLFW_KEY_S,
    GLFW_KEY_A,
    GLFW_KEY_D,
    GLFW_KEY_F,
    GLFW_KEY_G
};

constexpr KeySet PLAYER_2_KEYS =
{
    GLFW_KEY_I,
    GLFW_KEY_K,
    GLFW_KEY_J,
    GLFW_KEY_L,
    GLFW_KEY_SEMICOLON,
    GLFW_KEY_APOSTROPHE
};
