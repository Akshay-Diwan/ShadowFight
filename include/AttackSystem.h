#pragma once
#include "Player.h"
#include "glm/glm.hpp"

class AttackSystem {
    public:
        AttackSystem(){};
        bool detectAttack(Player& pA, Player& pD);
        void resetLastmID(Player& pA, Player& pD);
    private:
        bool detectCollision(std::vector<Capsule*> hitCapsules, std::vector<Capsule> hurtCapules);
        bool capsuleCollision(
            glm::vec3 A0, glm::vec3 A1, float r1,
            glm::vec3 B0, glm::vec3 B1, float r2
        );
};