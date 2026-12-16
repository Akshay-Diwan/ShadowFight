#pragma once
#include "CharacterState.h"
#include "glad/gl.h"
#include "GLFW/glfw3.h"
#include "animation/AnimationPlayer.h"
#include "CharacterAnimation.h"

class PlayerState{
    public:
    PlayerState(GLFWwindow* window, AnimationPlayer* player, CharacterAnimation* characterAnimator);
    void  updateState();
    const CharacterState& getState() const;
    CharacterAnimation* getAnimator() const;
    private:
    AnimationPlayer* player;
    CharacterAnimation* characterAnimator = nullptr;
    bool isKeyPress();
    CharacterState currentState{IDLE};
    GLFWwindow* window;
};

