#pragma once
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "CharacterState.h"
#include "AnimationState.h"
#include "map"
#include "animation/Animation.h"
#include "animation/AnimationManager.h"
#include "renderer/Skeletion.h"
#include "renderer/Renderer.h"
#include "GLFW/glfw3.h"
#include <map>
#include "Player.h"
/*
 Responsible for animation Management and updating frame
*/

struct AnimationConfig {
    AnimationState state;
    const char* filename;
};

const AnimationConfig animationConfigs[] = {
    // Punches
    { AnimationState::PUNCH,        "punch/punch.bin" },
    { AnimationState::HEAVY_PUNCH,  "punch/heavy_punch.bin" },
    { AnimationState::LOW_PUNCH,    "punch/low_punch.bin" },
    { AnimationState::UPPER_CUT,    "punch/upper_cut.bin" },
    { AnimationState::SPIN_PUNCH,   "punch/spinning_punch.bin" },
    { AnimationState::DOUBLE_PUNCH, "punch/double_punch.bin"},

    // Kicks
    { AnimationState::KICK,             "kicks/kick.bin" },
    { AnimationState::FRONT_KICK,        "kicks/front_kick.bin"},
    { AnimationState::SWEEP,            "kicks/sweep.bin" },
    { AnimationState::SHORT_JUMP_KICK,  "kicks/short_jump_kick.bin" },
    {AnimationState::BACK_KICK,         "kicks/back_kick.bin"},

    // Movement / acrobatics
    { AnimationState::MOVE_FRONT,  "move_front.bin" },
    { AnimationState::MOVE_BACK,   "move_back.bin" },
    { AnimationState::DOUGH,       "Dough.bin" },
    { AnimationState::JUMP,        "jump.bin" },
    { AnimationState::FRONT_ROLL,  "front_roll.bin" },
    { AnimationState::FRONT_FLIP,  "front_flip.bin" },
    { AnimationState::BACK_FLIP,   "back_flip.bin" },
    { AnimationState::BACK_ROLL,   "back_roll.bin" },

    // Defense
    { AnimationState::HIGH_BLOCK,  "block/high_block.bin" },
    { AnimationState::MIDDLE_BLOCK, "block/middle_block.bin"},
    // { AnimationState::}

    // Hit
    { AnimationState::HIGH_HIT,  "hit/high_hit.bin" },
    { AnimationState::MIDDLE_HIT, "hit/middle_hit.bin"},
    { AnimationState::HIGH_HIT_SHORT, "hit/high_hit_short.bin"},

    { AnimationState::HIGH_HIT_FALL,  "hit/high_hit_fall.bin" },
    { AnimationState::MIDDLE_HIT_FALL, "hit/middle_hit_fall.bin"},

    {AnimationState::LOSE, "lose_1.bin"}
    // { AnimationState::}

};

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
    void loadPlayerAnimations();
    GLFWwindow* window;

    std::map<AnimationState, Animation> animationMap;
    AnimationManager* animationManager;

    AnimationFrame idleFrame;
    AnimationFrame idleRelFrame;
    Skeleton skeleton;
    Renderer renderer;
    Player& player;
};
