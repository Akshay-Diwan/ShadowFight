#pragma once
#include "PlayerPosition.h"
#include "animation/Animation.h"
#include "CharacterState.h"
class Player{
    public:
    PlayerPosition playerPosition;
    AnimationFrame currentRelFrame;
    AnimationFrame idleFrame;
    float alphaM = 0.0f;
    CharacterState state = CharacterState::IDLE;
    int hp = 100; 
};