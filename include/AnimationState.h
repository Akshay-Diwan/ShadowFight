#pragma once 
enum class AnimationState {
    IDLE,
    CHANGE_DIRECTION,

    PUNCH,
    HEAVY_PUNCH,
    LOW_PUNCH,
    UPPER_CUT,
    SPIN_PUNCH,
    DOUBLE_PUNCH,

    KICK,
    FRONT_KICK,
    SWEEP,
    SHORT_JUMP_KICK,
    BACK_KICK,

    MOVE_BACK,
    MOVE_FRONT,
    DOUGH,
    JUMP,
    FRONT_ROLL,
    FRONT_FLIP,
    BACK_FLIP,
    BACK_ROLL,
    
    HIGH_BLOCK,
    MIDDLE_BLOCK,

    HIGH_HIT,
    MIDDLE_HIT,
    HIGH_HIT_SHORT,
    SWEEP_HIT,

    HIGH_HIT_FALL,
    MIDDLE_HIT_FALL,
    
    LOSE
};