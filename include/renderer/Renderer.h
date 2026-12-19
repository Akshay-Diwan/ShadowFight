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
        const Skeleton& skeleton
    );
    void renderFrame(
        const AnimationFrame& frame,
        const Skeleton& skeleton,
        const AnimationFrame& idleFrame
    );
    void initialRender(
        const AnimationFrame& idleFrame,
        const Skeleton& skeleton
    );
    glm::vec3 getOffset();
    void (*setCOMPosition)(float, float, bool);
    glm::vec2 (*getCOMPosition)();
    bool actuallyMoved = false;

    private:
    GLuint shaderProgram;
    Shader capsuleShader;
    GLint projectionLocation;
    GLint viewLocation;
    GLint modelLocation;
    glm::vec3 offset;
};