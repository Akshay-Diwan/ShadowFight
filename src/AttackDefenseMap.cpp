#include "AttackDefenseMap.h"
#include "AnimationState.h"
#include "stdlib.h"
#include <iostream>
void AttackDefenseMap::PopulateAnimationSystem()
{
    map.clear();

    map[
        { AnimationState::PUNCH, true, false }
    ] = AnimationState::HIGH_BLOCK;

    map[
        { AnimationState::PUNCH, false, false }
    ] = AnimationState::HIGH_HIT;
    
    map[
        { AnimationState::PUNCH, false, true }
    ] = AnimationState::HIGH_HIT_FALL;

    map[
        { AnimationState::KICK, true, false }
    ] = AnimationState::HIGH_BLOCK;

    map[
        { AnimationState::KICK, false, false }
    ] = AnimationState::HIGH_HIT;

    map[
        { AnimationState::KICK, false, true }
    ] = AnimationState::HIGH_HIT_FALL;

    map[
        {AnimationState::HEAVY_PUNCH, true, false}
    ] = AnimationState::MIDDLE_BLOCK;
    map[
        {AnimationState::HEAVY_PUNCH, false, false}
    ] = AnimationState::MIDDLE_HIT;
    map[
        {AnimationState::HEAVY_PUNCH, false, true}
    ] = AnimationState::MIDDLE_HIT_FALL;
}


const AnimationState AttackDefenseMap::getHandlingState(
    const ADKey& key
) const
{
    std::cout << "Key : " << (int)(key.attack) << std::endl;
    auto it = map.find(key);

    if (it != map.end())
        return it->second;

    return AnimationState::IDLE;
}