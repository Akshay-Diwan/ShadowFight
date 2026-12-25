#pragma once

#include <cstdint>
#include <vector>

struct NodePosition
{
    float x;
    float y;
    float z;
};

struct AnimationFrame
{
    int frameNo = 0;
    int mID = 0;
    std::vector<NodePosition> nodes;
};

struct Animation
{
    int32_t frameCount;
    std::vector<AnimationFrame> frames;
};