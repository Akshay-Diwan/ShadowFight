#pragma once
#include "CharacterState.h"
#include "glad/gl.h"
#include "GLFW/glfw3.h"
#include "animation/AnimationPlayer.h"
#include "CharacterAnimation.h"

class PlayerState{
    public:
    PlayerState(GLFWwindow* window, AnimationPlayer* player, CharacterAnimation* characterAnimator);
    void  updateState();
    CharacterState& getState();
    const CharacterState& getState() const;
    CharacterAnimation* getAnimator() const;

    private:
    // State transition handlers (state machine logic).
    void handleIdle(bool isTransistion);
    void handleBlock(bool isTransistion);
    void handleAttacking(bool isTransistion);
    void handleMoving(bool isTransistion);
    void handleBeingAttacked(bool isTransistion);
    void handleFallen(bool isTransistion);
    void handleKO(bool isTransistion);

    // Transition helpers.
    void transitionTo(CharacterState nextState);
    void stateHandler(bool isTransistion);
    bool isAnimationFinished() const;
    bool hasAttackKeyPress() const;
    bool hasMoveKeyPress() const;
    bool hasAnyActionKeyPress() const;

    AnimationPlayer* player = nullptr;
    CharacterAnimation* characterAnimator = nullptr;
    CharacterState currentState{CharacterState::IDLE};
    GLFWwindow* window = nullptr;

    // Conditions evaluated by the state machine.
    int hp = 100;
    bool isAttacked = false;
    bool isFallen = false;
};
