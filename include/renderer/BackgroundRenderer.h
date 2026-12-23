
#pragma once
#include <glad/gl.h>

#include <glm/glm.hpp>
#include <vector>
#include <string>
#include "renderer/Shader.h"

struct BackgroundLayer
{
    GLuint textureID = 0;

    glm::vec2 position{0.0f};
    glm::vec2 size{1.0f};

    float parallaxFactor = 0.0f;
    float opacity = 1.0f;
    bool visible = true;
    bool repeat = false;
};

class BackgroundRenderer
{
public:
    BackgroundRenderer();

    ~BackgroundRenderer();

    void addLayer(
        const std::string& imagePath,
        const glm::vec2& position,
        const glm::vec2& size,
        float opacity = 1.0f,
        float parallaxFactor = 0.0f,
        bool repeat = false
    );
    void render(float delta, float alphaB);

private:
    GLuint VAO = 0;
    GLuint VBO = 0;
    GLuint repVAO = 0;
    GLuint repVBO = 0;
    GLuint repEBO = 0;
    float offsetX = 100;
    std::vector<BackgroundLayer> layers;
    glm::mat4 projection;
    Shader bgShader;
    GLuint loadTexture(const std::string& path, bool repeat = false);
    void setupQuad();
};
