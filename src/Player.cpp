#include "Player.h"
#include "iostream"
#include "CapsuleIndex.h"
#define FIST_1 { \
    (int)CapsuleIndex::Edge17_1,     \
    (int)CapsuleIndex::Edge19_1, \
    (int)CapsuleIndex::Edge22_1, \
    (int)CapsuleIndex::Edge27_1, \
    (int)CapsuleIndex::EFingersS_1, \
    (int)CapsuleIndex::EHandC_1 \
}
#define FIST_2 {  \
    (int)CapsuleIndex::Edge17_2,    \
    (int)CapsuleIndex::Edge19_2,    \
    (int)CapsuleIndex::Edge22_2,    \
    (int)CapsuleIndex::Edge27_2,    \
    (int)CapsuleIndex::EFingersS_2, \
    (int)CapsuleIndex::EHandC_2     \
}
#define FOREARM_1 { \
    (int)CapsuleIndex::Edge17_1, \
    (int)CapsuleIndex::Edge19_1, \
    (int)CapsuleIndex::Edge22_1, \
    (int)CapsuleIndex::Edge27_1, \
    (int)CapsuleIndex::EFingersS_1, \
    (int)CapsuleIndex::EHandC_1, \
    (int)CapsuleIndex::EForearm_1, \
    (int)CapsuleIndex::EForearm_1_2 \
}
#define FOREARM_2 { \
    (int)CapsuleIndex::Edge17_2,  \
    (int)CapsuleIndex::Edge19_2, \
    (int)CapsuleIndex::Edge22_2, \
    (int)CapsuleIndex::Edge27_2, \
    (int)CapsuleIndex::EFingersS_2, \
    (int)CapsuleIndex::EHandC_2, \
    (int)CapsuleIndex::EForearm_2, \
    (int)CapsuleIndex::EForearm_2_2 \
}
void Player::loadHitCapsules(){
    //Kick
    std::vector<mIDHash> mIDList = {
        {8, 9, 0}
    };
    std::vector<std::vector<int>> capsuleIndexes = {  
        {2, 4, 5, 11, 12, 13, 14, 15, 17},
        {0, 1, 3, 6, 7, 8, 9, 10, 16}
    };
    std::vector<std::vector<std::vector<int>>> id;
    id.push_back(capsuleIndexes);
    loadAnimationHitCap(AnimationState::KICK, mIDList, id);
    mIDList = {
        {9, 12, 0}
    };
    loadAnimationHitCap(AnimationState::FRONT_KICK, mIDList, id);
    mIDList = {
        {8, 11, 0}
    };
    loadAnimationHitCap(AnimationState::BACK_KICK, mIDList, id);
    loadAnimationHitCap(AnimationState::SHORT_JUMP_KICK, mIDList, id);

    capsuleIndexes = {  
        {2, 4, 5, 11, 12, 13, 14, 15, 17, (int)CapsuleIndex::ECalf_2, (int)CapsuleIndex::ECalf_2_2},
        {0, 1, 3, 6, 7, 8, 9, 10, 16, (int)CapsuleIndex::ECalf_1, (int)CapsuleIndex::ECalf_1_2}
    };
    mIDList = {
        {11, 13, 0}
    };
    id.clear();
    id.push_back(capsuleIndexes);
    loadAnimationHitCap(AnimationState::SWEEP, mIDList, id);
    mIDList = {
        {16, 19, 0}
    };
    loadAnimationHitCap(AnimationState::AXE_JUMP_KICK, mIDList, id);
    mIDList = {
        {12, 14 ,0}
    };
    loadAnimationHitCap(AnimationState::REVERSE_DODGE_KICK, mIDList, id);

    //FRONT JUMP KICK
    capsuleIndexes = {  
        {0, 1, 3, 6, 7, 8, 9, 10, 16},
        {2, 4, 5, 11, 12, 13, 14, 15, 17},
    };
    mIDList = {
        {13, 17, 0}
    };
    id.clear();
    id.push_back(capsuleIndexes);
    loadAnimationHitCap(AnimationState::FRONT_JUMP_KICK, mIDList, id);
    mIDList = {
        {12, 15, 0}
    };
    loadAnimationHitCap(AnimationState::DODGE_KICK, mIDList, id);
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
    mIDList = {
        {10, 14, 0}
    };
    loadAnimationHitCap(AnimationState::UPPER_CUT, mIDList, id);
    capsuleIndexes = {
        {
            (int)CapsuleIndex::Edge17_2,
            (int)CapsuleIndex::Edge19_2,
            (int)CapsuleIndex::Edge22_2,
            (int)CapsuleIndex::Edge27_2,
            (int)CapsuleIndex::EFingersS_2,
            (int)CapsuleIndex::EHandC_2,
            (int)CapsuleIndex::EForearm_2,
            (int)CapsuleIndex::EForearm_2_2
        },
        {
            (int)CapsuleIndex::Edge17_1,
            (int)CapsuleIndex::Edge19_1,
            (int)CapsuleIndex::Edge22_1,
            (int)CapsuleIndex::Edge27_1,
            (int)CapsuleIndex::EFingersS_1,
            (int)CapsuleIndex::EHandC_1,
            (int)CapsuleIndex::EForearm_1,
            (int)CapsuleIndex::EForearm_1_2
        }
    };
    mIDList = {
        {0, 14, 0}
    };
    id.clear();
    id.push_back(capsuleIndexes);
    loadAnimationHitCap(AnimationState::SPIN_PUNCH, mIDList, id);

    mIDList = {
        {0, 20, 0}
    };
    id.clear();
    capsuleIndexes = {FOREARM_1, FOREARM_2};
    id.push_back(capsuleIndexes);
    loadAnimationHitCap(AnimationState::LOW_PUNCH, mIDList, id);
    mIDList = {
        {8, 10, 0},
        {17, 20, 1}
    };
    id.clear();
    capsuleIndexes = {FIST_1, FIST_2};
    id.push_back(capsuleIndexes);
    id.push_back({FOREARM_1, FOREARM_2});
    loadAnimationHitCap(AnimationState::DOUBLE_PUNCH, mIDList, id);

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