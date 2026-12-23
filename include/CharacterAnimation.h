#pragma once
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "CharacterState.h"
#include "AnimationState.h"
#include "map"
#include "animation/Animation.h"
#include  "animation/AnimationManager.h"
#include "renderer/Skeletion.h"
#include "renderer/Renderer.h"
#include "GLFW/glfw3.h"
#include <map>
#include "Player.h"
/*
 Responsible for animation Management and updating frame
*/
class CharacterAnimation {
public:
    CharacterAnimation(GLFWwindow* window, AnimationManager* animationManager, Player& player);

    void updateFrame();
    void setIdleFrame(const AnimationFrame* frame);
    void setAnimation(AnimationState state);
    AnimationFrame getIdle();
    Renderer* getRenderer();

private:
    void handleIDLE();
    void handleACTIVE();
    void updateAbsPosition();
    GLFWwindow* window;

    std::map<AnimationState, Animation> animationMap;
    AnimationManager* animationManager;

    AnimationFrame idleFrame;
    AnimationFrame idleRelFrame;
    Skeleton skeleton;
    Renderer renderer;
    Player& player;
};