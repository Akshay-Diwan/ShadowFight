#include "PlayerState.h"
#include "CharacterState.h"
#include "GLFW/glfw3.h"
#include "CharacterAnimation.h"
#include "animation/AnimationManager.h"
#include "stdio.h"
#include "iostream"
#include "KeyMap.h"
bool PlayerState::isAnimationFinished() const {
    return animationManager && !animationManager->isPlaying();
}

bool PlayerState::hasAttackKeyPress() const {
    return window && (glfwGetKey(window, player.keySet[(int)InputAction::Punch]) == GLFW_PRESS
     || glfwGetKey(window, player.keySet[(int)InputAction::Kick]) == GLFW_PRESS);
}

bool PlayerState::hasMoveKeyPress() const {
    return window && (glfwGetKey(window, player.keySet[(int)InputAction::Down]) == GLFW_PRESS 
    || glfwGetKey(window, player.keySet[(int)InputAction::Right]) == GLFW_PRESS 
    || glfwGetKey(window, player.keySet[(int)InputAction::Left]) == GLFW_PRESS ) ;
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
        case CharacterState::CHANGING_DIRECTION: handleDirectionChange(isTransistion); break;
    } 
    if (isAnimationFinished() && player.state != CharacterState::IDLE) {
        // End checkpoint reached.
        if(player.state == CharacterState::ATTACKING) {
            player.lastDetectedmID = -1;
        }
        characterAnimator->setIdleFrame(nullptr);
        if (hp == 0) {
            transitionTo(CharacterState::KO, player.towardsRight);
        } else {
            transitionTo(CharacterState::IDLE, player.towardsRight);
        }
    }
}
void PlayerState::transitionTo(CharacterState nextState, bool direction) {
    if (player.state == nextState) {
        // Self-loop transition (e.g. BEING_ATTACKED -> BEING_ATTACKED).
        // State machine can decide retrigger behavior; playback restart is intentionally not forced.
        stateHandler(false);
        return;
    }
    player.state = nextState;
    player.towardsRight = direction;
    stateHandler(true);
}

void PlayerState::handleIdle(bool isTransistion) {
    // Active IDLE behavior (no state transitions here).
    
}

void PlayerState::handleBlock(bool isTransistion) {
    if(isTransistion){
        if(attackedBy == AnimationState::KICK){
            characterAnimator->setAnimation(AnimationState::HIGH_BLOCK);
        }
    }
    
    // Active BLOCK behavior while block animation/state is active.
}
void PlayerState::handleDirectionChange(bool isTransistion){
    if(isTransistion){
        characterAnimator->setAnimation(AnimationState::CHANGE_DIRECTION);
    }
}
void PlayerState::handleAttacking(bool isTransistion) {
    // Active ATTACKING behavior while attack animation/state is active.
    // std::cout << "handle attack" << std::endl;
    if(isTransistion){
        if(glfwGetKey(window, player.keySet[(int)InputAction::Punch]) == GLFW_PRESS){
            characterAnimator->setAnimation(AnimationState::DOUBLE_PUNCH);
        }
        else if(glfwGetKey(window, player.keySet[(int)InputAction::Kick]) == GLFW_PRESS){
            characterAnimator->setAnimation(AnimationState::KICK);
            player.animationState = AnimationState::KICK;
        }
    }
}

void PlayerState::handleMoving(bool isTransistion) {
    if(isTransistion){
        int Front = player.towardsRight? (int)InputAction::Right : (int)InputAction::Left;
        int Back = player.towardsRight? (int)InputAction::Left : (int)InputAction::Right;

        if(glfwGetKey(window, player.keySet[Front]) == GLFW_PRESS && glfwGetKey(window, player.keySet[(int)InputAction::Up]) == GLFW_PRESS){
            characterAnimator->setAnimation(AnimationState::FRONT_FLIP);
        }
        else if(glfwGetKey(window, player.keySet[Front]) == GLFW_PRESS && glfwGetKey(window, player.keySet[(int)InputAction::Down]) == GLFW_PRESS){
            characterAnimator->setAnimation(AnimationState::FRONT_ROLL);
        }
        else if(glfwGetKey(window, player.keySet[Back]) == GLFW_PRESS){
            characterAnimator->setAnimation(AnimationState::MOVE_BACK);
        }
        else if(glfwGetKey(window, player.keySet[(int)InputAction::Down]) == GLFW_PRESS){
            characterAnimator->setAnimation(AnimationState::DOUGH);
        }
        else if(glfwGetKey(window, player.keySet[Front]) == GLFW_PRESS){
            characterAnimator->setAnimation(AnimationState::MOVE_FRONT);
        }
        else if(glfwGetKey(window, player.keySet[(int)InputAction::Up]) == GLFW_PRESS){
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
            transitionTo(CharacterState::FALLEN, player.towardsRight);
        } else {
            transitionTo(CharacterState::IDLE, player.towardsRight);
        }  
    }
}
void PlayerState::handleFallen(bool isTransistion) {
    // Active FALLEN behavior while fallen state is active.
}

void PlayerState::handleKO(bool isTransistion) {
    // Active KO behavior (terminal state).
}
