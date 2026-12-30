#include "Player.h"
#include "iostream"
#include "CapsuleIndex.h"

void Player::loadHitCapsules(){
    //Kick
    std::vector<mIDHash> mIDList = {
        {0, 20, 0}
    };
    std::vector<std::vector<int>> capsuleIndexes = {  
        {2, 4, 5, 11, 12, 13, 14, 15, 17},
        {0, 1, 3, 6, 7, 8, 9, 10, 16}
    };
    std::vector<std::vector<std::vector<int>>> id;
    id.push_back(capsuleIndexes);
    loadAnimationHitCap(AnimationState::KICK, mIDList, id);

    //Punch
    mIDList = {
        {6, 7, 0}
    };
    capsuleIndexes = {
        {
            (int)CapsuleIndex::Edge17_2,
            (int)CapsuleIndex::Edge19_2,
            (int)CapsuleIndex::Edge22_2,
            (int)CapsuleIndex::Edge27_2,
            (int)CapsuleIndex::EFingersS_2,
            (int)CapsuleIndex::EHandC_2
        },
        {
            (int)CapsuleIndex::Edge17_1,
            (int)CapsuleIndex::Edge19_1,
            (int)CapsuleIndex::Edge22_1,
            (int)CapsuleIndex::Edge27_1,
            (int)CapsuleIndex::EFingersS_1,
            (int)CapsuleIndex::EHandC_1
        }
    };
    id.clear();
    id.push_back(capsuleIndexes);
    loadAnimationHitCap(AnimationState::PUNCH, mIDList, id);
    mIDList = {
        {4, 18, 0}
    };
    loadAnimationHitCap(AnimationState::HEAVY_PUNCH, mIDList, id);


}
void Player::loadAnimationHitCap(AnimationState state, std::vector<mIDHash>  mIDList, std::vector<std::vector<std::vector<int>>> indexes){
    mIDCapsuleMap capsuleMap;
    std::cout << "Hit Capsules: " << std::endl;
    for(int i = 0; i < mIDList.size(); i++){
        std::vector<int> mIdx[2] = {indexes[i][0], indexes[i][1]};
        std::vector<std::vector<Capsule*>> res(2);

        for(int j = 0; j < mIdx[0].size(); j++){
            res[0].push_back(&this->capsules[mIdx[0][j]]);
            res[1].push_back(&this->capsules[mIdx[1][j]]);
            std::cout << this->capsules[mIdx[0][j]].edgeName << std::endl;
        }   
        capsuleMap.push_back(res); 
    }
    this->hitCapsule.addHitCapsules(state, mIDList, capsuleMap);
}