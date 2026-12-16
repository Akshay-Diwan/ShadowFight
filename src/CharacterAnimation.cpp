#include "animation/loader.h"
#include "CharacterAnimation.h"
#include "iostream"
#include "animation/AnimationPlayer.h"
CharacterAnimation::CharacterAnimation(GLFWwindow* window, AnimationPlayer* player)
: 
window(window),
player(player)
{
    setIdle(loadInitialIdleFrame());
    Animation animation = loadAnimation("C:/Users/AKSHAY/Desktop/ShadowFight/assets/kick.bin", idleFrame);
    animationMap[DOUBLE_PUNCH] = animation;
     std::cout << "Idle nodes: "
          << idleFrame.nodes.size()
          << std::endl;
          
    std::cout << skeleton.bones.size() << std::endl;
    if (!renderer.initialize(idleFrame, skeleton))
    {
        std::cerr << "Renderer initialization failed\n";
    }
};

void CharacterAnimation::bindState(CharacterState* sharedState)
{
    state = sharedState;
}
void CharacterAnimation::setIdle(const AnimationFrame& frame){
        if (state) {
            *state = IDLE;
        }
        idleFrame = frame;
}
AnimationFrame CharacterAnimation::getIdle(){
    return idleFrame;
}
void CharacterAnimation::setAnimation(CharacterState newState)
{
    auto it = animationMap.find(newState);

    if (it == animationMap.end()) {
        std::cerr << "Animation not found in map\n";
        return;
    }
    if (state) {
        *state = newState;
    }
    player->setAnimation(&it->second);
    player->play();
}

void CharacterAnimation::updateFrame()
{
    CharacterState currentState = state ? *state : IDLE;
    if (currentState == IDLE) {
        handleIDLE();
    }
    else {
        handleACTIVE();
    }
}

void CharacterAnimation::handleIDLE(){
    renderer.renderFrame(
        animationMap[DOUBLE_PUNCH].frames[0],
        skeleton,
        idleFrame
    );
}
void CharacterAnimation::handleACTIVE(){
    player->update(1.0f / 60.0f);
    const AnimationFrame* currentFrame =
        player->getCurrentFrame();
        if (currentFrame)
        {
            renderer.renderFrame(
                *currentFrame,
                skeleton,
                idleFrame
            );
        }
}