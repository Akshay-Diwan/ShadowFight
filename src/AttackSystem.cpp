#include "AttackSystem.h"
#include "stdlib.h"
#include "algorithm"

bool AttackSystem::detectAttack(Player& pA, Player& pB){
    
    int currentmID = pA.hitCapsule.getmID(pA.animationState, pA.currentRelFrame.frameNo);
    int side = (pA.facingScreen == pA.towardsRight)?0:1;
    std::vector<Capsule*>* temp = pA.hitCapsule.getHitCapsules(pA.animationState, currentmID,side);
    if(temp == nullptr) return false;
    if(currentmID > pA.lastDetectedmID && detectCollision(*pA.hitCapsule.getHitCapsules(pA.animationState, currentmID,side), pB.hurtCapsules)){
        pA.lastDetectedmID = currentmID; 
        return true;
    }
    return false;

}
bool AttackSystem::detectCollision(std::vector<Capsule*> hitCapsules, std::vector<Capsule*> hurtCapules){
    for(Capsule* hurtCapsule: hurtCapules){
        for(Capsule* hitCapsules: hitCapsules){
            if(capsuleCollision(
                (*hurtCapsule).currentP1, (*hurtCapsule).currentP2, (*hurtCapsule).radius1,
                (*hitCapsules).currentP1, (*hitCapsules).currentP2, (*hitCapsules).radius1
            )) return true;
        }
    }
    return false;
}

bool AttackSystem::capsuleCollision(
    glm::vec3 A0, glm::vec3 A1, float r1,
    glm::vec3 B0, glm::vec3 B1, float r2)
{
    glm::vec3 u = A1 - A0;
    glm::vec3 v = B1 - B0;
    glm::vec3 w = A0 - B0;

    float a = dot(u, u);
    float b = dot(u, v);
    float c = dot(v, v);
    float d = dot(u, w);
    float e = dot(v, w);

    float denom = a*c - b*b;

    float s = 0.0f;
    float t = 0.0f;

    if (a < 1e-8f && c < 1e-8f) {
        s = t = 0.0f;
    }
    else if (a < 1e-8f) {
        t = std::clamp(e / c, 0.0f, 1.0f);
    }
    else if (c < 1e-8f) {
        s = std::clamp(-d / a, 0.0f, 1.0f);
    }
    else {
        s = denom > 1e-8f
            ? std::clamp((b*e - c*d) / denom, 0.0f, 1.0f)
            : 0.0f;

        t = std::clamp((b*s + e) / c, 0.0f, 1.0f);
        t = std::clamp((b*s + e) / c, 0.0f, 1.0f);
        s = std::clamp((b*t - d) / a, 0.0f, 1.0f);
        t = std::clamp((b*s + e) / c, 0.0f, 1.0f);
    }

    glm::vec3 p = A0 + (u * s);
    glm::vec3 q = B0 + (v * t);

    glm::vec3 diff = p - q;

    float distSq = dot(diff, diff);
    float radiusSum = r1 + r2;
    return distSq <= radiusSum * radiusSum;
}