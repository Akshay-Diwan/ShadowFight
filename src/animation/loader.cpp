#include <cstdint>
#include <fstream>
#include <vector>
#include <stdexcept>
#include "animation/loader.h"
#include <algorithm>
#include "iostream"
#include <glm/glm.hpp>

float yBias = 65.0f;
AnimationFrame loadInitialIdleFrame(bool towardsRight, bool facingScreen)
{
    int XdirectionMultiplier = (towardsRight?1:-1);
    int YdirectionMultiplier = (facingScreen?1:-1);

    std::ifstream file(
        "C:/Users/AKSHAY/Desktop/ShadowFight/assets/move_front.bin",
        std::ios::binary
    );

    if (!file)
        throw std::runtime_error("Failed to open initial animation");

    int32_t frameCount = 0;

    file.read(reinterpret_cast<char*>(&frameCount), sizeof(frameCount));

    if (!file || frameCount <= 0)
        throw std::runtime_error("Invalid frame count");

    uint8_t padding = 0;

    file.read(reinterpret_cast<char*>(&padding), sizeof(padding));

    if (!file)
        throw std::runtime_error("Failed to read padding byte");

    int32_t nodeCount = 0;

    file.read(reinterpret_cast<char*>(&nodeCount), sizeof(nodeCount));

    if (!file || nodeCount <= 0 || nodeCount > 10000)
        throw std::runtime_error("Invalid node count");

    AnimationFrame animationFrame;
    animationFrame.nodes.reserve(
        static_cast<std::size_t>(nodeCount)
    );

    for (int32_t node = 0; node < nodeCount; ++node)
    {
        float x, binY, binZ;

        file.read(reinterpret_cast<char*>(&x), sizeof(x));
        file.read(reinterpret_cast<char*>(&binY), sizeof(binY));
        file.read(reinterpret_cast<char*>(&binZ), sizeof(binZ));

        if (!file)
            throw std::runtime_error(
                "Unexpected end of animation file at node " +
                std::to_string(node)
            );

        NodePosition position;
        position.x = x * XdirectionMultiplier;
        position.y = (-(binZ) + yBias) * YdirectionMultiplier;
        position.z = binY ;

        animationFrame.nodes.push_back(position);
    }

    return animationFrame;
}

AnimationFrame createAbsoluteFrame(const AnimationFrame& idleFrame, const AnimationFrame& deltaFrame, const glm::vec3 offset){
    AnimationFrame absFrame;
    absFrame.nodes.reserve(idleFrame.nodes.size());
    for(int i = 0; i < idleFrame.nodes.size(); i++){
        NodePosition position;
        position.x = idleFrame.nodes[i].x + deltaFrame.nodes[i].x - offset.x;
        position.y = idleFrame.nodes[i].y + deltaFrame.nodes[i].y - offset.y;
        position.z = idleFrame.nodes[i].z + deltaFrame.nodes[i].z - offset.z;
        
        absFrame.nodes.push_back(position);
    }
    return absFrame;
}
Animation loadAnimation(const std::string& filename, const AnimationFrame& idleFrame, bool towardsRight, bool facingScreen)
{
    int XdirectionMultiplier = (towardsRight?1:-1);
    int YdirectionMultiplier = (facingScreen?1:-1);
    
    std::ifstream file(filename, std::ios::binary);

    if (!file)
        throw std::runtime_error("Failed to open animation: " + filename);

    Animation animation;

    // frameCount
    file.read(
        reinterpret_cast<char*>(&animation.frameCount),
        sizeof(int32_t)
    );

    if (!file)
        throw std::runtime_error("Failed to read frame count");

    animation.frames.reserve(animation.frameCount);
    float minX = 1000;
    float maxX = -1000;
    float minY = 1000;
    float maxY = -1000;
    float minZ = 1000;
    float maxZ = -1000;
    for (int frame = 0; frame < animation.frameCount; ++frame)
    {
        // Padding byte
        uint8_t padding;

        file.read(
            reinterpret_cast<char*>(&padding),
            sizeof(uint8_t)
        );

        // Number of nodes
        int32_t nodeCount;

        file.read(
            reinterpret_cast<char*>(&nodeCount),
            sizeof(int32_t)
        );

        if (!file)
            throw std::runtime_error("Failed to read node count");

        AnimationFrame animationFrame;
        animationFrame.nodes.reserve(nodeCount);
        // std::cout << "Frame: " << frame << "\n";
        for (int node = 0; node < nodeCount; ++node)
        {
            float x;
            float binY;
            float binZ;

            file.read(reinterpret_cast<char*>(&x), sizeof(float));
            file.read(reinterpret_cast<char*>(&binY), sizeof(float));
            file.read(reinterpret_cast<char*>(&binZ), sizeof(float));

            if (!file)
                throw std::runtime_error("Unexpected end of animation file");

            NodePosition position;

            // BIN stores:
            // x, z, -y
            //
            // Convert back to Blender coordinates:
            // x, y, z

            position.x = ((x * XdirectionMultiplier) - idleFrame.nodes[node].x) ;
            position.y = ((-binZ + yBias) *  YdirectionMultiplier) - idleFrame.nodes[node].y;
            position.z = (binY - idleFrame.nodes[node].z);
            // if(node == 18){
            //     std::cout << filename << " X: " << position.x << std::endl;
            // }
            // std::cout << position.x << " " << position.y << " " << position.z << "\n";
            // minX = std::min(minX, position.x);
            // maxX = std::max(maxX, position.x);

            // minY = std::min(minY, position.y);
            // maxY = std::max(maxY, position.y);

            // minZ = std::min(minZ, position.z);
            // maxZ = std::max(maxZ, position.z);

            animationFrame.nodes.push_back(position);
        }

        animation.frames.push_back(std::move(animationFrame));
    }
    // std::cout << "Coordinates : " << "\n"  
    // << "X: " << minX << ", " << maxX << "\n"
    // << "Y: " << minY << ", " << maxY << "\n"
    // << "Z: " << minZ << ", " << maxZ << std::endl;
    return animation;
}