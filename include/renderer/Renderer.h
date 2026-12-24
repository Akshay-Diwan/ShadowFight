#pragma once
#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>
#include <cstdint>

#include "animation/Animation.h"
#include "renderer/Skeletion.h"
#include "renderer/Shader.h"
#include "string"
#include "renderer/Figure.h"


class Renderer
{
public:
    Renderer();
    ~Renderer();

    bool initialize(
        const AnimationFrame& frame,
        const Skeleton& skeleton,
        std::vector<Capsule>& capsules,
        bool swap
    );
    void renderFrame(
        const AnimationFrame& frame,
        const Skeleton& skeleton,
        const AnimationFrame& idleFrame,
        const float alphaM,
        std::vector<Capsule>& capsules,
        bool swap
        // glm::vec3 offset = glm::vec3(0.0f,0.0f,0.0f)
    );
    void initialRender(
        const AnimationFrame& idleFrame,
        const Skeleton& skeleton,
        std::vector<Capsule>& capsules,
        bool swap
    );

    private:
    GLuint shaderProgram;
    Shader capsuleShader;
    GLint projectionLocation;
    GLint viewLocation;
    GLint modelLocation;
};