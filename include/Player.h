#pragma once
#include "PlayerPosition.h"
#include "animation/Animation.h"
#include "AnimationState.h"
#include "CharacterState.h"
#include "renderer/Capsule.h"
#include "KeyMap.h"
#include "set"
#include "HitCapsule.h"

// using FrameHitCapsules = std::vector<std::vector<Capsule*>>;
// using AnimationHitCapsules = std::map<AnimationState, FrameHitCapsules>;

inline std::string ignoreHurtCapsules[9] = {
    "Edge", "EFinger", "Ehand", "EHeel", "EHeap", "EToe", "EThigh", "EPelvisM", "EStomach"
}; 
class Player{
    public:
    Player(std::vector<Capsule> capsules):
    capsules(capsules)
    {
        for(Capsule& capsule: this->capsules){
            bool skip = false;
            for(std::string& igName: ignoreHurtCapsules){
                if(capsule.edgeName.find(igName) != std::string::npos) {
                    skip = true; break;
                }
            }
            if(!skip) hurtCapsules.push_back(&capsule);
        }
        loadHitCapsules();
    }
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
    HitCapsule hitCapsule;
    std::vector<Capsule*> hurtCapsules;
    std::map<AnimationState, int> damageMap;
    int lastDetectedmID = -1;
    private:
    void loadHitCapsules();
    void loadAnimationHitCap(AnimationState state, std::vector<mIDHash>  mIDList, std::vector<std::vector<std::vector<int>>> indexes);
    
};