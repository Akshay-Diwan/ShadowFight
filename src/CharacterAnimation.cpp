#include "animation/loader.h"
#include "CharacterAnimation.h"
#include "iostream"
#include "animation/AnimationPlayer.h"
#include "AnimationState.h"
CharacterAnimation::CharacterAnimation(GLFWwindow* window, AnimationPlayer* player)
: 
window(window),
player(player)
{
    idleFrame = loadInitialIdleFrame();
    Animation kickAnimation = loadAnimation("C:/Users/AKSHAY/Desktop/ShadowFight/assets/kick.bin", idleFrame);
    animationMap[AnimationState::KICK] = kickAnimation;
    Animation punchAnimation = loadAnimation("C:/Users/AKSHAY/Desktop/ShadowFight/assets/punch.bin", idleFrame);
    animationMap[AnimationState::DOUBLE_PUNCH] = punchAnimation;
    Animation doughAnimation = loadAnimation("C:/Users/AKSHAY/Desktop/ShadowFight/assets/Dough.bin", idleFrame);
    animationMap[AnimationState::DOUGH] = doughAnimation;
    Animation moveBackAnimation = loadAnimation("C:/Users/AKSHAY/Desktop/ShadowFight/assets/move_back.bin", idleFrame);
    animationMap[AnimationState::MOVE_BACK] = moveBackAnimation;
    Animation moveFrontAnimation = loadAnimation("C:/Users/AKSHAY/Desktop/ShadowFight/assets/move_front.bin", idleFrame);
    animationMap[AnimationState::MOVE_FRONT] = moveFrontAnimation;
    Animation JumpAnimation = loadAnimation("C:/Users/AKSHAY/Desktop/ShadowFight/assets/jump.bin", idleFrame);
    animationMap[AnimationState::JUMP] = JumpAnimation;
    Animation frontFlipAnimation = loadAnimation("C:/Users/AKSHAY/Desktop/ShadowFight/assets/front_roll.bin", idleFrame);
    animationMap[AnimationState::FRONT_ROLL] = frontFlipAnimation;
    Animation frontRollAnimation = loadAnimation("C:/Users/AKSHAY/Desktop/ShadowFight/assets/front_flip.bin", idleFrame);
    animationMap[AnimationState::FRONT_FLIP] = frontRollAnimation;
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
void CharacterAnimation::setIdleFrame(const AnimationFrame* frame){
        if(frame == nullptr){
            glm::vec3 offset = renderer.getOffset();   
            renderer.setCOMPosition(offset.x, offset.y, true);
            if(renderer.actuallyMoved)
                offset = glm::vec3(0,0,0);
            idleFrame = createAbsoluteFrame(idleFrame, *player->getLastFrame(), offset);
            return;
        }
        idleFrame = *frame;
}
AnimationFrame CharacterAnimation::getIdle(){
    return idleFrame;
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
    player->setAnimation(&it->second);
    player->play();
}

void CharacterAnimation::updateFrame()
{
    CharacterState currentState = state ? *state : CharacterState::IDLE;
    if (currentState == CharacterState::IDLE) {
        handleIDLE();
    }
    else {
        handleACTIVE();
    }
}

void CharacterAnimation::handleIDLE(){
    // Render idle pose. If an attack clip exists, use its first frame as a base pose reference
    // the same way the previous code did; otherwise render the idle frame as both.
    auto it = animationMap.find(AnimationState::KICK);
    const AnimationFrame& baseFrame = (it != animationMap.end() && !it->second.frames.empty())
        ? it->second.frames[0]
        : idleFrame;

    renderer.renderFrame(
        baseFrame,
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
