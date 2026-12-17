#pragma once
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "CharacterState.h"
#include "AnimationState.h"
#include "map"
#include "animation/Animation.h"
#include  "animation/AnimationPlayer.h"
#include "renderer/Skeletion.h"
#include "renderer/Renderer.h"
#include "GLFW/glfw3.h"
#include <map>

class CharacterAnimation {
public:
    CharacterAnimation(GLFWwindow* window, AnimationPlayer* player);

    void updateFrame();
    void setIdleFrame(const AnimationFrame* frame);
    void setAnimation(AnimationState state);
    AnimationFrame getIdle();
    void bindState(CharacterState* sharedState);
    Renderer* getRenderer();

private:
    void handleIDLE();
    void handleACTIVE();

    GLFWwindow* window;

    std::map<AnimationState, Animation> animationMap;
    AnimationPlayer* player;

    AnimationFrame idleFrame;
    Skeleton skeleton;
    Renderer renderer;

    CharacterState* state = nullptr;
};