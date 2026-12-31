#include "animation/loader.h"
#include "CharacterAnimation.h"
#include "iostream"
#include "animation/AnimationManager.h"
#include "AnimationState.h"
#include "algorithm"
#include "Boundary.h"
#include "Asset.h"
CharacterAnimation::CharacterAnimation(GLFWwindow* window, AnimationManager* animationManager, Player& player)
: 
window(window),
animationManager(animationManager),
player(player)
{
    player.idleFrame = loadInitialIdleFrame(player.playerPosition.rootOffset);
    std::cout << "Loaded Intial frame " << std::endl;
    loadPlayerAnimations();
    
    idleRelFrame = animationMap[AnimationState::KICK].frames[0];
    player.currentRelFrame = animationMap[AnimationState::KICK].frames[0];
     std::cout << "Idle nodes: "
          << player.idleFrame.nodes.size()
          << std::endl;
          
    std::cout << skeleton.bones.size() << std::endl;
    std::cout << "Done Loading!" << std::endl;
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
                // player.playerPosition.rootOffset = (player.playerPosition.rootOffset + XdirectionMultiplier * player.currentRelFrame.nodes[18].x, , 
                player.playerPosition.rootOffset += XdirectionMultiplier * player.currentRelFrame.nodes[18].x;
                player.playerPosition.rootOffset = std::min(std::max(player.playerPosition.rootOffset, GameBoundary::LEFT_BOUNDARY), GameBoundary::RIGHT_BOUNDARY);
                std::cout << "Root offset: " << player.playerPosition.rootOffset << std::endl;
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
    player.animationState = newState;
    auto it = animationMap.find(newState);

    if (it == animationMap.end()) {
        std::cerr << "Animation not found in map for state = " << (int)newState << std::endl;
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
    player.playerPosition.absPosition = std::min(GameBoundary::RIGHT_BOUNDARY, std::max(GameBoundary::LEFT_BOUNDARY, player.playerPosition.rootOffset +  (XdirectionMultiplier * player.currentRelFrame.nodes[18].x)));
        // glm::vec3 offset = glm::vec3(,0.0f, 0.0f);
    
}

void CharacterAnimation::loadPlayerAnimations() {
    for (const auto& config : animationConfigs) {
        std::string ani = "animations/";
        std::string result = ani + config.filename;
        std::string fullPath = getAssetPath(result).string();
        std::cout << fullPath << std::endl;
        Animation animation = loadAnimation(
            fullPath,
            player.idleFrame,
            player.playerPosition.rootOffset
        );

        animationMap[config.state] = std::move(animation);
    }
}


