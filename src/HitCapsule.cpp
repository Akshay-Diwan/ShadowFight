#include "HitCapsule.h"
#include "renderer/Capsule.h"
#include "stdexcept"
#include <iostream>

int HitCapsule::getmID(AnimationState state, int frameNo){
    if(AnimationMIDmap.find(state) == AnimationMIDmap.end()) {
        return -1;
    }
    std::vector<mIDHash>& mIDList = AnimationMIDmap[state];
    for(mIDHash& hash : mIDList){
        if(frameNo >= hash.l && frameNo <= hash.h){
            std::cout << "frameNo: " << frameNo << " hash ID: " << hash.mID << std::endl;
            return hash.mID;
        }
    }
    return -1;
}

std::vector<Capsule*>* HitCapsule::getHitCapsules(AnimationState state, int mID, int side){
    if(mID == -1) return nullptr;
    if(AnimationHitCapsuleMap.find(state) == AnimationHitCapsuleMap.end()) throw std::invalid_argument("state not found");
    mIDCapsuleMap& capsuleMap = AnimationHitCapsuleMap[state];
    return &capsuleMap[mID][side];
}

void HitCapsule::addHitCapsules(AnimationState state, std::vector<mIDHash> mIDList, mIDCapsuleMap CapsuleMap){
    AnimationHitCapsuleMap[state] = CapsuleMap;
    AnimationMIDmap[state] = mIDList;
}