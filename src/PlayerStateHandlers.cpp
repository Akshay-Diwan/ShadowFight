#include "PlayerState.h"
#include "CharacterState.h"
#include "GLFW/glfw3.h"
#include "CharacterAnimation.h"
#include "animation/AnimationManager.h"
#include "stdio.h"
#include "iostream"

bool PlayerState::isAnimationFinished() const {
    return animationManager && !animationManager->isPlaying();
}

bool PlayerState::hasAttackKeyPress() const {
    return window && (glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS
     || glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS);
}

bool PlayerState::hasMoveKeyPress() const {
    return window && (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS 
    || glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS 
    || glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS ) ;
}

bool PlayerState::hasAnyActionKeyPress() const {
    return hasAttackKeyPress() || hasMoveKeyPress();
}

void PlayerState::stateHandler(bool isTransistion){
        switch (player.state) {
        case CharacterState::ATTACKING: handleAttacking(isTransistion); break;
        case CharacterState::IDLE: handleIdle(isTransistion); break;
        case CharacterState::BLOCK: handleBlock(isTransistion); break;
        case CharacterState::MOVING: handleMoving(isTransistion); break;
        case CharacterState::BEING_ATTACKED: handleBeingAttacked(isTransistion); break;
        case CharacterState::FALLEN: handleFallen(isTransistion); break;
        case CharacterState::KO: handleKO(isTransistion); break;
    } 
    if (isAnimationFinished() && player.state != CharacterState::IDLE) {
        // End checkpoint reached.
        characterAnimator->setIdleFrame(nullptr);
        if (hp == 0) {
            transitionTo(CharacterState::KO);
        } else {
            transitionTo(CharacterState::IDLE);
        }
    }
}
void PlayerState::transitionTo(CharacterState nextState) {
    if (player.state == nextState) {
        // Self-loop transition (e.g. BEING_ATTACKED -> BEING_ATTACKED).
        // State machine can decide retrigger behavior; playback restart is intentionally not forced.
        stateHandler(false);
        return;
    }
    player.state = nextState;
    stateHandler(true);
}

void PlayerState::handleIdle(bool isTransistion) {
    // Active IDLE behavior (no state transitions here).

}

void PlayerState::handleBlock(bool isTransistion) {
    // Active BLOCK behavior while block animation/state is active.
}

void PlayerState::handleAttacking(bool isTransistion) {
    // Active ATTACKING behavior while attack animation/state is active.
    std::cout << "handle attack" << std::endl;
    if(isTransistion){
        if(glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS){
            characterAnimator->setAnimation(AnimationState::DOUBLE_PUNCH);
        }
        else if(glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS){
            characterAnimator->setAnimation(AnimationState::KICK);
        }
    }
}

void PlayerState::handleMoving(bool isTransistion) {
    if(isTransistion){
        if(glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS && glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS){
            characterAnimator->setAnimation(AnimationState::FRONT_FLIP);
        }
        else if(glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS && glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS){
            characterAnimator->setAnimation(AnimationState::FRONT_ROLL);
        }
        else if(glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS){
            characterAnimator->setAnimation(AnimationState::MOVE_BACK);
        }
        else if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS){
            characterAnimator->setAnimation(AnimationState::DOUGH);
        }
        else if(glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS){
            characterAnimator->setAnimation(AnimationState::MOVE_FRONT);
        }
        else if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS){
            characterAnimator->setAnimation(AnimationState::JUMP);
        }
    }
    else {
    }
    // Active MOVING behavior while movement animation/state is active.
}
void PlayerState::handleBeingAttacked(bool isTransistion) {
    // Active BEING_ATTACKED behavior while hit reaction is active.
    if(isTransistion){

    }
    if (isAnimationFinished()) {
        // End checkpoint reached: evaluate isFallen?
        if (isFallen) {
            transitionTo(CharacterState::FALLEN);
        } else {
            transitionTo(CharacterState::IDLE);
        }  
    }
}
void PlayerState::handleFallen(bool isTransistion) {
    // Active FALLEN behavior while fallen state is active.
}

void PlayerState::handleKO(bool isTransistion) {
    // Active KO behavior (terminal state).
}
