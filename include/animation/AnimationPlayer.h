// AnimationPlayer.h

#pragma once

#include "animation/Animation.h"

class AnimationPlayer
{
public:

    AnimationPlayer();

    void setAnimation(const Animation* animation);

    void play();
    void stop();

    void update(float deltaTime);
    bool isPlaying();

    const AnimationFrame* getCurrentFrame() const;
    const AnimationFrame* getLastFrame() const;

private:

    const Animation* animation;

    int currentFrame;

    float frameTimer;

    float frameDuration;

    bool playing;
};