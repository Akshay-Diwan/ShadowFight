#pragma once
#include "stdlib.h"
#include "vector"
#include "map"
#include "AnimationState.h"
#include "renderer/Capsule.h"

using mIDCapsuleMap = std::vector<std::vector<std::vector<Capsule*>>>;
struct mIDHash {
    int l; int h; int mID;
};

class HitCapsule{
    public:
    std::map<AnimationState, mIDCapsuleMap> AnimationHitCapsuleMap; 
    std::map<AnimationState, std::vector<mIDHash>> AnimationMIDmap;
    int getmID(AnimationState state, int frameNo);
    std::vector<Capsule*>* getHitCapsules(AnimationState state, int mID, int side);
    void addHitCapsules(AnimationState state, std::vector<mIDHash> mIDList, mIDCapsuleMap CapsuleMap);
};