#include "PlayerState.h"
#include "CharacterState.h"
#include "GLFW/glfw3.h"
#include "CharacterAnimation.h"
#include "animation/AnimationManager.h"
#include "stdio.h"
#include "stdlib.h"
#include "set"
#include "iostream"
#include "KeyMap.h"
#include "AttackDefenseMap.h"


std::set<AnimationState> changeFacingSet = {AnimationState::FRONT_KICK}; 

bool PlayerState::isAnimationFinished() const {
    return animationManager && !animationManager->isPlaying();
}

bool PlayerState::hasAttackKeyPress(){
    if (glfwGetKey(window, player.keySet[(int)InputAction::Punch]) == GLFW_PRESS && !pressedActions[(int)InputAction::Punch]){
        pressedActions[(int)InputAction::Punch] = true; lastPressTime[(int)InputAction::Punch] = glfwGetTime(); return true;
    }
    if(glfwGetKey(window, player.keySet[(int)InputAction::Kick]) == GLFW_PRESS && !pressedActions[(int)InputAction::Kick]){
        pressedActions[(int)InputAction::Kick] = true; lastPressTime[(int)InputAction::Kick] = glfwGetTime(); return true;
    }
    return false;
}
bool PlayerState::hasMoveKeyPress()
{
    bool anyPressed = false;

    const int keys[] = {
        (int)InputAction::Down,
        (int)InputAction::Up,
        (int)InputAction::Right,
        (int)InputAction::Left
    };

    for (int key : keys)
    {
        if (glfwGetKey(window, player.keySet[key]) == GLFW_PRESS
            && !pressedActions[key])
        {
            pressedActions[key] = true;
            lastPressTime[key] = glfwGetTime();
            anyPressed = true;
        }
    }
    return anyPressed;
}
bool PlayerState::hasContinousMove() {
    return pressedActions[(int)InputAction::Left] != pressedActions[(int)InputAction::Right]; 
}
bool PlayerState::hasMoveKeyPressIgnoreLeftRight(){
        if(!hasMoveKeyPress()) return false;
        if((pressedActions[(int)InputAction::Left] || pressedActions[(int)InputAction::Right]) &&
         !(pressedActions[(int)InputAction::Down] || pressedActions[(int)InputAction::Up])){
            return false;
         }
         return true;
}

bool PlayerState::isDoubleTapPunch() {
    // std::cout << "check double punch " << std::endl;
    if(glfwGetKey(window, player.keySet[(int)InputAction::Punch]) == GLFW_PRESS && !pressedActions[(int)InputAction::Punch]){
        std::cout << "time difference: " << glfwGetTime() - lastPressTime[(int)InputAction::Punch] << std::endl;
        if(glfwGetTime() - lastPressTime[(int)InputAction::Punch] < 0.5){
            std::cout << "Double tap detected!" << std::endl;
            pressedActions[(int)InputAction::Punch] = true;
            return true;
        }
    }
    return false;
} 

void PlayerState::hasAnyKeyReleased()
{
    for (size_t i = 0; i < pressedActions.size(); i++)
    {
        if (glfwGetKey(window, player.keySet[i]) == GLFW_RELEASE)
        {
            pressedActions[i] = false;
        }
    }
}
bool PlayerState::hasAnyActionKeyPress() {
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
         if (changeFacingSet.find(player.animationState) != changeFacingSet.end()) {
            player.facingScreen = !player.facingScreen;
            std::cout << "Change face " << std::endl;
        }
        if(player.state == CharacterState::ATTACKING) {
            player.lastDetectedmID = -1;
        }
        if(player.state == CharacterState::KO) return;
        characterAnimator->setIdleFrame(nullptr);
        if (player.hp == 0) {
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
void PlayerState::transitionTo(CharacterState nextState, bool direction, bool isTransistion){
        if (isTransistion) {
            player.state = nextState;
            player.towardsRight = direction;
            stateHandler(true);
            return;
    }
    stateHandler(false);
}
void PlayerState::handleIdle(bool isTransistion) {
    // Active IDLE behavior (no state transitions here).
    
}

void PlayerState::handleBlock(bool isTransistion) {
    if(isTransistion){
        AnimationState newState = AttackDefenseMap::GetInstance().getHandlingState({attackedBy, true, false});
        player.hp = std::max(player.hp - (damage - 5), 0);
        if(player.hp == 0){
            newState = AttackDefenseMap::GetInstance().getHandlingState({attackedBy, false, true});
        }
        characterAnimator->setAnimation(newState);

    }
}
void PlayerState::handleDirectionChange(bool isTransistion){
    if(isTransistion){
        characterAnimator->setAnimation(AnimationState::CHANGE_DIRECTION);
    }
}
void PlayerState::handleAttacking(bool isTransistion) {
    if (isTransistion) {
        const bool punch = glfwGetKey(window, player.keySet[(int)InputAction::Punch]) == GLFW_PRESS;
        const bool kick  = glfwGetKey(window, player.keySet[(int)InputAction::Kick])  == GLFW_PRESS;
        const bool up    = glfwGetKey(window, player.keySet[(int)InputAction::Up])    == GLFW_PRESS;
        const bool down  = glfwGetKey(window, player.keySet[(int)InputAction::Down])  == GLFW_PRESS;

        const int Front  = player.towardsRight ? (int)InputAction::Right : (int)InputAction::Left;
        const int Back   = player.towardsRight ? (int)InputAction::Left  : (int)InputAction::Right;
        const bool front = glfwGetKey(window, player.keySet[Front]) == GLFW_PRESS;
        const bool back  = glfwGetKey(window, player.keySet[Back])  == GLFW_PRESS;

        if (punch) {
            if      (front) characterAnimator->setAnimation(AnimationState::HEAVY_PUNCH);
            else if (down)  characterAnimator->setAnimation(AnimationState::LOW_PUNCH);
            else if (back)  characterAnimator->setAnimation(AnimationState::SPIN_PUNCH);
            else if (up)    characterAnimator->setAnimation(AnimationState::UPPER_CUT);
            else            characterAnimator->setAnimation(AnimationState::PUNCH);
        }
        else if (kick) {
            if      (back && up)    characterAnimator->setAnimation(AnimationState::AXE_JUMP_KICK);
            else if (front && up)   characterAnimator->setAnimation(AnimationState::FRONT_JUMP_KICK);
            else if (back && down)  characterAnimator->setAnimation(AnimationState::REVERSE_DODGE_KICK);
            else if (front && down) characterAnimator->setAnimation(AnimationState::DODGE_KICK);
            else if (front)         characterAnimator->setAnimation(AnimationState::FRONT_KICK);
            else if (down)          characterAnimator->setAnimation(AnimationState::SWEEP);
            else if (back)          characterAnimator->setAnimation(AnimationState::BACK_KICK);
            else if (up)            characterAnimator->setAnimation(AnimationState::SHORT_JUMP_KICK);
            else                    characterAnimator->setAnimation(AnimationState::KICK);
        }
    }
}

void PlayerState::handleMoving(bool isTransistion) {
    if (isTransistion) {
        const int Front  = player.towardsRight ? (int)InputAction::Right : (int)InputAction::Left;
        const int Back   = player.towardsRight ? (int)InputAction::Left  : (int)InputAction::Right;
        const bool front = pressedActions[(int)Front];
        const bool back  = pressedActions[(int)Back];
        const bool up    = pressedActions[(int)InputAction::Up];
        const bool down  = pressedActions[(int)InputAction::Down];

        if      (back && up)    characterAnimator->setAnimation(AnimationState::BACK_FLIP);
        else if (back && down)  characterAnimator->setAnimation(AnimationState::BACK_ROLL);
        else if (front && up)   characterAnimator->setAnimation(AnimationState::FRONT_FLIP);
        else if (front && down) characterAnimator->setAnimation(AnimationState::FRONT_ROLL);
        else if (back)          characterAnimator->setAnimation(AnimationState::MOVE_BACK);
        else if (down)          characterAnimator->setAnimation(AnimationState::DOUGH);
        else if (front)         characterAnimator->setAnimation(AnimationState::MOVE_FRONT);
        else if (up)            characterAnimator->setAnimation(AnimationState::JUMP);
    }
}

void PlayerState::handleBeingAttacked(bool isTransistion) {
    // Active BEING_ATTACKED behavior while hit reaction is active.
    if(isTransistion){

        player.hp = std::max(player.hp - damage, 0);
        AnimationState newState = AttackDefenseMap::GetInstance().getHandlingState({attackedBy, false, false});
        if(player.hp <= 0){
            std::cout << "HP : 0 detected!";
            newState = AttackDefenseMap::GetInstance().getHandlingState({attackedBy, false, true});
        }
        characterAnimator->setIdleFrame(nullptr);

        characterAnimator->setAnimation(newState);
    }
}
void PlayerState::handleFallen(bool isTransistion) {
    // Active FALLEN behavior while fallen state is active.
}

void PlayerState::handleKO(bool isTransistion) {
    if(isTransistion){
        characterAnimator->setIdleFrame(nullptr);
        characterAnimator->setAnimation(AnimationState::LOSE);
    }
    // Active KO behavior (terminal state).
}
