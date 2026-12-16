#include "PlayerState.h"
#include "CharacterState.h"
#include "glad/gl.h"
#include "GLFW/glfw3.h"
#include "CharacterAnimation.h"
#include "animation/AnimationPlayer.h"

PlayerState::PlayerState(GLFWwindow* window, AnimationPlayer* player, CharacterAnimation* characterAnimator)
:
window(window)
{
    this->player = player;
    this->characterAnimator = characterAnimator;
    if (this->characterAnimator) {
        this->characterAnimator->bindState(&currentState);
    }
};

CharacterState& PlayerState::getState() {
    return currentState;
}

const CharacterState& PlayerState::getState() const {
    return currentState;
}

CharacterAnimation* PlayerState::getAnimator() const {
    return characterAnimator;
}

void PlayerState::updateState() {
    // State-transition system
    if (currentState == CharacterState::IDLE) {
        if (hp == 0){ transitionTo(CharacterState::KO); }
        else if (isAttacked){ transitionTo(CharacterState::BLOCK); }
        else if (hasAttackKeyPress()) { transitionTo(CharacterState::ATTACKING); }
        else if (hasMoveKeyPress()) { transitionTo(CharacterState::MOVING);}
    }  
    else if (currentState == CharacterState::BLOCK) {
        return;
    }
    else if (currentState == CharacterState::ATTACKING || currentState == CharacterState::MOVING || currentState == CharacterState::BEING_ATTACKED || currentState == CharacterState::FALLEN) {
        if (isAttacked) {
            transitionTo(CharacterState::BEING_ATTACKED);
        }
    }
    stateHandler(false);
}
