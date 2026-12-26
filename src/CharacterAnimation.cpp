#include "animation/loader.h"
#include "CharacterAnimation.h"
#include "iostream"
#include "animation/AnimationManager.h"
#include "AnimationState.h"
CharacterAnimation::CharacterAnimation(GLFWwindow* window, AnimationManager* animationManager, Player& player)
: 
window(window),
animationManager(animationManager),
player(player)
{
    player.idleFrame = loadInitialIdleFrame(player.playerPosition.rootOffset);
    Animation kickAnimation = loadAnimation("C:/Users/AKSHAY/Desktop/ShadowFight/assets/kick.bin", player.idleFrame, player.playerPosition.rootOffset);
    animationMap[AnimationState::KICK] = kickAnimation;
    Animation punchAnimation = loadAnimation("C:/Users/AKSHAY/Desktop/ShadowFight/assets/punch.bin", player.idleFrame, player.playerPosition.rootOffset);
    animationMap[AnimationState::DOUBLE_PUNCH] = punchAnimation;
    Animation doughAnimation = loadAnimation("C:/Users/AKSHAY/Desktop/ShadowFight/assets/Dough.bin", player.idleFrame, player.playerPosition.rootOffset);
    animationMap[AnimationState::DOUGH] = doughAnimation;
    Animation moveBackAnimation = loadAnimation("C:/Users/AKSHAY/Desktop/ShadowFight/assets/move_back.bin", player.idleFrame, player.playerPosition.rootOffset);
    animationMap[AnimationState::MOVE_BACK] = moveBackAnimation;
    Animation moveFrontAnimation = loadAnimation("C:/Users/AKSHAY/Desktop/ShadowFight/assets/move_front.bin", player.idleFrame, player.playerPosition.rootOffset);
    animationMap[AnimationState::MOVE_FRONT] = moveFrontAnimation;
    Animation JumpAnimation = loadAnimation("C:/Users/AKSHAY/Desktop/ShadowFight/assets/jump.bin", player.idleFrame, player.playerPosition.rootOffset);
    animationMap[AnimationState::JUMP] = JumpAnimation;
    Animation frontFlipAnimation = loadAnimation("C:/Users/AKSHAY/Desktop/ShadowFight/assets/front_roll.bin", player.idleFrame, player.playerPosition.rootOffset);
    animationMap[AnimationState::FRONT_ROLL] = frontFlipAnimation;
    Animation frontRollAnimation = loadAnimation("C:/Users/AKSHAY/Desktop/ShadowFight/assets/front_flip.bin", player.idleFrame, player.playerPosition.rootOffset);
    animationMap[AnimationState::FRONT_FLIP] = frontRollAnimation;
    Animation highBlockAnimation = loadAnimation("C:/Users/AKSHAY/Desktop/ShadowFight/assets/high_block.bin", player.idleFrame, player.playerPosition.rootOffset);
    animationMap[AnimationState::HIGH_BLOCK] = highBlockAnimation;
    idleRelFrame = kickAnimation.frames[0];
    player.currentRelFrame = kickAnimation.frames[0];
     std::cout << "Idle nodes: "
          << player.idleFrame.nodes.size()
          << std::endl;
          
    std::cout << skeleton.bones.size() << std::endl;
    if (!renderer.initialize(player.idleFrame, skeleton, player))
    {
        std::cerr << "Renderer initialization failed\n";
    }
};
void CharacterAnimation::setIdleFrame(const AnimationFrame* frame){
    int XdirectionMultiplier = (player.towardsRight?1:-1);

        if(frame == nullptr){
            float offset = (player.currentRelFrame).nodes[18].x * (1 - player.alphaM);
            // if(player.playerPosition.absPosition >= 958.721 || player.playerPosition.absPosition <= -302.435){
            //     if(player.playerPosition.absPosition >= 958.721) {
            //         offset = player.currentRelFrame.nodes[18].x - (958.721 - player.playerPosition.rootOffset);
            //         player.playerPosition.rootOffset = 958.721;
            //         player.playerPosition.absPosition = 958.721;
            //     }
            //     else {
            //         std::cout << "Limit set " << std::endl;
            //         offset = player.currentRelFrame.nodes[18].x - (-302.435 - player.playerPosition.rootOffset);
            //         player.playerPosition.rootOffset = -302.435;
            //         player.playerPosition.absPosition = -302.435;
            //     }
            // }
            // else{
                player.playerPosition.rootOffset += XdirectionMultiplier * player.currentRelFrame.nodes[18].x;
            // }  
            // std::cout << "AlphaM" << player.alphaM << std::endl;
            player.idleFrame = createAbsoluteFrame(player.idleFrame, player.currentRelFrame.nodes[18].x * XdirectionMultiplier, glm::vec3(offset, 0, 0));
            auto it = animationMap.find(AnimationState::KICK);
            player.currentRelFrame = (it != animationMap.end() && !it->second.frames.empty())
            ? it->second.frames[0]
            : player.idleFrame;
            return;
        }
        player.idleFrame = *frame;
}
AnimationFrame CharacterAnimation::getIdle(){
    return player.idleFrame;
}
Renderer* CharacterAnimation::getRenderer(){
    return &this->renderer;
}

void CharacterAnimation::setAnimation(AnimationState newState)
{
    auto it = animationMap.find(newState);

    if (it == animationMap.end()) {
        std::cerr << "Animation not found in map for state\n";
        return;
    }
    // Playback only: the state machine (PlayerState) owns currentState.
    animationManager->setAnimation(&it->second);
    animationManager->play();
}

void CharacterAnimation::updateFrame()
{
    // if (player.state == CharacterState::IDLE) {
    //     handleIDLE();
    // }
    // else {
        handleACTIVE();
    // }
}

void CharacterAnimation::handleIDLE(){
    // Render idle pose. If an attack clip exists, use its first frame as a base pose reference
    // the same way the previous code did; otherwise render the idle frame as both.
    auto it = animationMap.find(AnimationState::KICK);
    const AnimationFrame& baseFrame = (it != animationMap.end() && !it->second.frames.empty())
        ? it->second.frames[0]
        : player.idleFrame;

    // renderer.renderFrame(
    //     baseFrame,
    //     skeleton,
    //     player.idleFrame,
    //     0.0f
    // );
}
void CharacterAnimation::handleACTIVE(){
    int XdirectionMultiplier = (player.towardsRight?1:-1);
    
    animationManager->update(1.0f / 60.0f);
    if (player.state != CharacterState::IDLE){
        AnimationFrame currentRelFrame = *animationManager->getCurrentFrame();
        player.playerPosition.delta = currentRelFrame.nodes[18].x - player.currentRelFrame.nodes[18].x;
        player.currentRelFrame = currentRelFrame;
    }
    else {
        player.playerPosition.delta = 0;
        player.currentRelFrame = idleRelFrame;
    }
    player.playerPosition.absPosition = player.playerPosition.rootOffset +  (XdirectionMultiplier * player.currentRelFrame.nodes[18].x);
        // glm::vec3 offset = glm::vec3(,0.0f, 0.0f);
    
}


