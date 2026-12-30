// AnimationManager.cpp

#include "animation/AnimationManager.h"


AnimationManager::AnimationManager()
    : animation(nullptr),
      currentFrame(0),
      frameTimer(0.0f),
      frameDuration(1.0f / 10.0f),
      playing(false)
{
}


void AnimationManager::setAnimation(
    const Animation* anim)
{
    animation = anim;

    currentFrame = 0;
    frameTimer = 0.0f;
}


void AnimationManager::play()
{
    playing = true;
}

void AnimationManager::stop()
{
    playing = false;

    currentFrame = 0;
    frameTimer = 0.0f;
}
bool AnimationManager::isPlaying(){
    return playing;
}


void AnimationManager::update(float deltaTime)
{
    if (!playing)
        return;

    if (animation == nullptr)
        return;

    if (animation->frameCount <= 0)
        return;


    frameTimer += deltaTime;


    while (frameTimer >= frameDuration)
    {
        frameTimer -= frameDuration;

        currentFrame++;

        if (currentFrame >= animation->frameCount)
        {
            stop();
            currentFrame = animation->frameCount - 1;
            // currentFrame = 0;
        }
    }
}


const AnimationFrame*
AnimationManager::getCurrentFrame() const
{
    if (animation == nullptr)
        return nullptr;

    if (animation->frames.empty())
        return nullptr;

    return &animation->frames[currentFrame];
}

const AnimationFrame*
AnimationManager::getLastFrame() const 
{
    return &animation->frames[animation->frameCount - 1];
}
