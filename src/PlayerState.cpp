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
 
void PlayerState::updateState(bool direction, bool isAttacked, int damage) {
    // State-transition system
    hasAnyKeyReleased();                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                 ;
    if (player.state == CharacterState::IDLE) {
        if (player.hp == 0){ transitionTo(CharacterState::KO, direction); }
        else if (isAttacked){ this->damage = damage; transitionTo(CharacterState::BLOCK, direction); }
        else if (hasAttackKeyPress()) { transitionTo(CharacterState::ATTACKING, direction); }
        else if (hasMoveKeyPress() || hasContinousMove()) { transitionTo(CharacterState::MOVING, direction);}
        // else if (hasContinousMove()) {}
    }  
    else if (player.state == CharacterState::ATTACKING || player.state == CharacterState::MOVING || player.state == CharacterState::BEING_ATTACKED || player.state == CharacterState::FALLEN) {
        if (isAttacked) {
            this->damage = damage; 
            transitionTo(CharacterState::BEING_ATTACKED , direction);
        }
        if(player.state == CharacterState::ATTACKING && 
            isDoubleTapPunch() &&
            (player.animationState == AnimationState::HEAVY_PUNCH)
        ){
            // characterAnimator->setIdleFrame(player.currentRelFrame);
            characterAnimator->setAnimation(AnimationState::DOUBLE_PUNCH);
        }
        if(player.state == CharacterState::MOVING &&
            (player.animationState == AnimationState::MOVE_FRONT || player.animationState == AnimationState::MOVE_BACK)
        ){
            if (hasAttackKeyPress()) { transitionTo(CharacterState::ATTACKING, direction); }
            else if (hasMoveKeyPressIgnoreLeftRight()) { transitionTo(CharacterState::MOVING, direction, true);}
        }
    }
    stateHandler(false);
}
