#pragma once
#include <map>
#include <vector>
#include <string>
#include "AnimationState.h"

struct ADKey
{
    AnimationState attack;
    bool isBlocking;
    bool isFallen;

    bool operator<(const ADKey& other) const
    {
        return std::tie(attack, isBlocking, isFallen) <
               std::tie(other.attack, other.isBlocking, other.isFallen);
    }
};

class AttackDefenseMap
{
private:

    std::map<ADKey, AnimationState> map;
    AttackDefenseMap() = default;

public:
    // Prevent copying
    AttackDefenseMap(const AttackDefenseMap&) = delete;
    AttackDefenseMap& operator=(const AttackDefenseMap&) = delete;

    // Global access
    static AttackDefenseMap& GetInstance()
    {
        static AttackDefenseMap instance;
        return instance;
    }

    // Populate system
    void PopulateAnimationSystem();
    void AddToMap(AnimationState attack_state, AnimationState block_state, AnimationState hit_state, AnimationState fall_state);
    // Retrieve animations
    const AnimationState getHandlingState(
        const ADKey& key
    ) const;
};