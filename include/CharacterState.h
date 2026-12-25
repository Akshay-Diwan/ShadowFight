#pragma once

enum class CharacterState {
    IDLE,
    CHANGING_DIRECTION,
    KO,
    BLOCK,
    ATTACKING,
    MOVING,
    BEING_ATTACKED,
    FALLEN
};