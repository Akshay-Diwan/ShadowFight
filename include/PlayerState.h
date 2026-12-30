#pragma once
#include "CharacterState.h"
#include "glad/gl.h"
#include "GLFW/glfw3.h"
#include "animation/AnimationManager.h"
#include "CharacterAnimation.h"
#include "Player.h"

using PressedAction = std::array<bool, 6>; 
using LastPressTime = std::array<double, 6>;
class PlayerState{
    public:
    PlayerState(GLFWwindow* window, AnimationManager* animationManager, CharacterAnimation* characterAnimator, Player& player);
    void updateState(bool direction, bool isAttacked, int damage);
    AnimationState attackedBy = AnimationState::IDLE;

    private:
    // State transition handlers (state machine logic).
    int damage = 0;
    PressedAction pressedActions = {false, false, false, false, false, false};
    LastPressTime lastPressTime = {0, 0, 0, 0, 0, 0};
    void handleIdle(bool isTransistion);
    void handleBlock(bool isTransistion);
    void handleAttacking(bool isTransistion);
    void handleMoving(bool isTransistion);
    void handleBeingAttacked(bool isTransistion);
    void handleFallen(bool isTransistion);
    void handleKO(bool isTransistion);
    void handleDirectionChange(bool isTransistion);
    // Transition helpers.
    void transitionTo(CharacterState nextState,bool direction);
    void transitionTo(CharacterState nextState, bool direction, bool isTransistion);
    void stateHandler(bool isTransistion);
    bool isAnimationFinished() const;
    bool isDoubleTapPunch();
    bool isDoubleTapMove();
    bool hasAttackKeyPress();
    bool hasMoveKeyPress();
    bool hasMoveKeyPressIgnoreLeftRight();
    bool hasContinousMove();
    bool hasAnyActionKeyPress() ;
    void hasAnyKeyReleased();
    


    AnimationManager* animationManager = nullptr;
    CharacterAnimation* characterAnimator = nullptr;
    Player& player;
    GLFWwindow* window = nullptr;

    // Conditions evaluated by the state machine.
    int hp = 100;
    bool isFallen = false;
};
