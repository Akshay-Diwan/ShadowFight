#pragma once
#include "PlayerPosition.h"
#include "animation/Animation.h"
#include "AnimationState.h"
#include "CharacterState.h"
#include "renderer/Capsule.h"
#include "KeyMap.h"

using FrameHitCapsules = std::vector<std::vector<Capsule*>>;
using AnimationHitCapsules = std::map<AnimationState, FrameHitCapsules>;

class Player{
    public:
    PlayerPosition playerPosition;
    AnimationFrame currentRelFrame;
    AnimationFrame idleFrame;
    float alphaM = 0.0f;
    CharacterState state = CharacterState::IDLE;
    AnimationState animationState = AnimationState::IDLE;
    int hp = 100; 
    bool towardsRight = false;
    bool facingScreen = true;
    KeySet keySet;
    std::vector<Capsule> capsules;
    AnimationHitCapsules animationHitCapsules;
    int lastDetectedmID = -1;
};