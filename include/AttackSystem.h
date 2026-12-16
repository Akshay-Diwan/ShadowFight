#pragma once

#include <algorithm>
#include <functional>
#include <cstdint>
#include <limits>

enum class PlayerState
{
    Idle,
    Block,
    Attacking,
    Other
};

enum class PlayerId
{
    Player1,
    Player2
};

struct PlayerCombatData
{
    float hp = 100.0f;
    float attackDamage = 10.0f;
    float blockDamageMultiplier = 0.25f;

    PlayerState state = PlayerState::Idle;

    // True only during the active frames of the current attack.
    bool attackActive = false;

    // Give each attack a new ID when a new attack starts.
    // This prevents the same attack from damaging the opponent every frame.
    std::uint64_t attackInstanceId = 0;

    // Last attack instance from each opponent that damaged this player.
    std::uint64_t lastHitByPlayer1 = std::numeric_limits<std::uint64_t>::max();
    std::uint64_t lastHitByPlayer2 = std::numeric_limits<std::uint64_t>::max();
};

struct AttackResult
{
    bool player1WasHit = false;
    bool player2WasHit = false;

    float damageToPlayer1 = 0.0f;
    float damageToPlayer2 = 0.0f;
};

class AttackSystem
{
public:
    // The callback must test the attacker's hitboxes against the defender's
    // hurtboxes. Keep the geometry/capsule implementation outside this class.
    using HitTest = std::function<bool(
        const PlayerCombatData& attacker,
        const PlayerCombatData& defender)>;

    // Call this during the combat update. It checks both attack directions.
    // A player can only deal damage while alive, Attacking, and attackActive.
    AttackResult update(
        PlayerCombatData& player1,
        PlayerCombatData& player2,
        const HitTest& hitTest)
    {
        AttackResult result{};

        if (!hitTest)
            return result;

        // Evaluate both directions before changing either HP value.
        // This allows simultaneous hits to register in the same update.
        result.player2WasHit = tryAttack(
            player1, player2, player2.lastHitByPlayer1, hitTest);

        result.player1WasHit = tryAttack(
            player2, player1, player1.lastHitByPlayer2, hitTest);

        if (result.player2WasHit)
            result.damageToPlayer2 = calculateDamage(player1, player2);

        if (result.player1WasHit)
            result.damageToPlayer1 = calculateDamage(player2, player1);

        player1.hp = std::max(0.0f, player1.hp - result.damageToPlayer1);
        player2.hp = std::max(0.0f, player2.hp - result.damageToPlayer2);

        return result;
    }

private:
    static bool tryAttack(
        PlayerCombatData& attacker,
        PlayerCombatData& defender,
        std::uint64_t& defenderLastHitAttackId,
        const HitTest& hitTest)
    {
        // Dead players cannot attack.
        if (attacker.hp <= 0.0f)
            return false;

        if (attacker.state != PlayerState::Attacking || !attacker.attackActive)
            return false;

        // Do not apply the same attack more than once.
        if (attacker.attackInstanceId == defenderLastHitAttackId)
            return false;

        if (!hitTest(attacker, defender))
            return false;

        defenderLastHitAttackId = attacker.attackInstanceId;
        return true;
    }

    static float calculateDamage(
        const PlayerCombatData& attacker,
        const PlayerCombatData& defender)
    {
        if (attacker.hp <= 0.0f)
            return 0.0f;

        float damage = std::max(0.0f, attacker.attackDamage);

        // Idle and Block both reduce incoming damage as in the proposed design.
        if (defender.state == PlayerState::Idle ||
            defender.state == PlayerState::Block)
        {
            damage *= std::clamp(
                defender.blockDamageMultiplier, 0.0f, 1.0f);
        }

        return damage;
    }
};
