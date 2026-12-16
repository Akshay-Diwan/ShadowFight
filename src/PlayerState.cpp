#include "PlayerState.h"
#include "CharacterState.h"
#include "glad/gl.h"
#include "GLFW/glfw3.h"
#include "iostream"
#include "CharacterAnimation.h"
#include "animation/AnimationPlayer.h"
#include "animation/loader.h"

PlayerState::PlayerState(GLFWwindow* window, AnimationPlayer* player, CharacterAnimation* characterAnimator)
:
window(window)
{
    this->player = player;
    this->characterAnimator = characterAnimator;
    this->characterAnimator->bindState(&currentState);
};

const CharacterState& PlayerState::getState() const {
    return currentState;
}

CharacterAnimation* PlayerState::getAnimator() const {
    return characterAnimator;
}

bool PlayerState::isKeyPress(){
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    {
        if(currentState != DOUBLE_PUNCH){
            std::cout << "Key Pressed" << std::endl;
            currentState = DOUBLE_PUNCH;
            std::cout << "Stored current State" << std::endl;
            characterAnimator->setAnimation(currentState);
            return true;
        }
        return false;
    }
    else return false;
}

void PlayerState::updateState(){
        CharacterState state = currentState;
        if(state != IDLE){
            if(!player->isPlaying()){
                currentState = IDLE;
                AnimationFrame newIdle = createAbsoluteFrame(characterAnimator->getIdle(), *player->getCurrentFrame());
                characterAnimator->setIdle(newIdle);
            }
        }
        else {
            isKeyPress();
        }
}