#pragma once
#include "Player.h"
struct AttackSystemResponse {
    bool isAttack = false;
    Player* attacking = nullptr;
    Player* beingAttacked = nullptr;
    int damage = 0;
};