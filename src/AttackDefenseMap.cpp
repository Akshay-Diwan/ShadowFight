#include "AttackDefenseMap.h"
#include "AnimationState.h"
#include "stdlib.h"
#include <iostream>
void AttackDefenseMap::AddToMap(AnimationState attack_state, AnimationState block_state, AnimationState hit_state, AnimationState fall_state){
    map[{attack_state, true, false}] = block_state;
    map[{attack_state, false, false}] = hit_state;
    map[{attack_state, false, true}] = fall_state;

}
void AttackDefenseMap::PopulateAnimationSystem()
{
    map.clear();
    AddToMap(AnimationState::PUNCH, AnimationState::HIGH_BLOCK, AnimationState::HIGH_HIT, AnimationState::HIGH_HIT_FALL);
    AddToMap(AnimationState::HEAVY_PUNCH, AnimationState::MIDDLE_BLOCK, AnimationState::MIDDLE_HIT, AnimationState::MIDDLE_HIT_FALL);
    AddToMap(AnimationState::LOW_PUNCH, AnimationState::LOW_BLOCK, AnimationState::LOW_HIT, AnimationState::SWEEP_HIT_FALL);
    AddToMap(AnimationState::SPIN_PUNCH, AnimationState::HIGH_BLOCK, AnimationState::SPIN_HIT, AnimationState::SPIN_HIT_FALL);
    AddToMap(AnimationState::UPPER_CUT, AnimationState::HIGH_BLOCK, AnimationState::HIGH_HIT_SHORT, AnimationState::HIGH_HIT_FALL);

    AddToMap(AnimationState::KICK, AnimationState::HIGH_BLOCK, AnimationState::HIGH_HIT, AnimationState::HIGH_HIT_FALL);
    AddToMap(AnimationState::FRONT_KICK, AnimationState::MIDDLE_BLOCK, AnimationState::MIDDLE_HIT, AnimationState::MIDDLE_HIT_FALL);
    AddToMap(AnimationState::BACK_KICK, AnimationState::MIDDLE_BLOCK, AnimationState::MIDDLE_HIT, AnimationState::MIDDLE_HIT_FALL);
    AddToMap(AnimationState::SHORT_JUMP_KICK, AnimationState::HIGH_BLOCK, AnimationState::HIGH_HIT, AnimationState::HIGH_HIT_FALL);
    AddToMap(AnimationState::SWEEP, AnimationState::SWEEP_BLOCK, AnimationState::SWEEP_HIT, AnimationState::SWEEP_HIT_FALL);
    AddToMap(AnimationState::FRONT_JUMP_KICK, AnimationState::HIGH_BLOCK, AnimationState::HIGH_HIT, AnimationState::HIGH_HIT_FALL);
    AddToMap(AnimationState::AXE_JUMP_KICK, AnimationState::OVERHEAD_BLOCK, AnimationState::OVERHEAD_HIT, AnimationState::OVERHEAD_HIT_FALL);
    AddToMap(AnimationState::REVERSE_DODGE_KICK, AnimationState::HIGH_BLOCK, AnimationState::HIGH_HIT, AnimationState::HIGH_HIT_FALL);
    AddToMap(AnimationState::REVERSE_DODGE_KICK, AnimationState::HIGH_BLOCK, AnimationState::SPIN_HIT, AnimationState::SPIN_HIT_FALL);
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