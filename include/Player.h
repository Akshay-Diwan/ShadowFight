#pragma once
#include "PlayerPosition.h"
#include "animation/Animation.h"
#include "CharacterState.h"
#include "renderer/Capsule.h"
#include "KeyMap.h"
class Player{
    public:
    PlayerPosition playerPosition;
    AnimationFrame currentRelFrame;
    AnimationFrame idleFrame;
    float alphaM = 0.0f;
    CharacterState state = CharacterState::IDLE;
    int hp = 100; 
    bool towardsRight = false;
    bool facingScreen = true;
    KeySet keySet;
    std::vector<Capsule> capsules;

};