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
 
void PlayerState::updateState(bool needsDirectionChange) {
    // State-transition system
    if (player.state == CharacterState::IDLE) {
        if (hp == 0){ transitionTo(CharacterState::KO); }
        else if (isAttacked){ transitionTo(CharacterState::BLOCK); }
        else if (hasAttackKeyPress()) { transitionTo(CharacterState::ATTACKING); }
        else if (needsDirectionChange){transitionTo(CharacterState::CHANGING_DIRECTION);}
        else if (hasMoveKeyPress()) { transitionTo(CharacterState::MOVING);}
    }  
    else if (player.state == CharacterState::BLOCK) {
        return;
    }
    else if (player.state == CharacterState::ATTACKING || player.state == CharacterState::MOVING || player.state == CharacterState::BEING_ATTACKED || player.state == CharacterState::FALLEN) {
        if (isAttacked) {
            transitionTo(CharacterState::BEING_ATTACKED);
        }
    }
    stateHandler(false);
}
