#include "PlayerState.h"
#include "CharacterState.h"
#include "glad/gl.h"
#include "GLFW/glfw3.h"
#include "CharacterAnimation.h"
#include "animation/AnimationManager.h"

 PlayerState::PlayerState(GLFWwindow* window, AnimationManager* animationManager, CharacterAnimation* characterAnimator, Player& player)
 :
 window(window),
 player(player)
 {
     this->animationManager = animationManager;
     this->characterAnimator = characterAnimator;
 }
 
void PlayerState::updateState(bool direction) {
    // State-transition system
    if (player.state == CharacterState::IDLE) {
        if (hp == 0){ transitionTo(CharacterState::KO, direction); }
        else if (isAttacked){ transitionTo(CharacterState::BLOCK, direction); }
        else if (hasAttackKeyPress()) { transitionTo(CharacterState::ATTACKING, direction); }
        else if (hasMoveKeyPress()) { transitionTo(CharacterState::MOVING, direction);}
    }  
    else if (player.state == CharacterState::BLOCK) {
        return;
    }
    else if (player.state == CharacterState::ATTACKING || player.state == CharacterState::MOVING || player.state == CharacterState::BEING_ATTACKED || player.state == CharacterState::FALLEN) {
        if (isAttacked) {
            transitionTo(CharacterState::BEING_ATTACKED , direction);
        }
    }
    stateHandler(false);
}
