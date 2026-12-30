#pragma once

#include <chrono>
#include <string>
#include <glad/gl.h>
#include <glm/glm.hpp>
#include "renderer/Shader.h"

class HealthBarRenderer
{
public:
    explicit HealthBarRenderer(const std::string& playerImagePath);
    ~HealthBarRenderer();

    HealthBarRenderer(const HealthBarRenderer&) = delete;
    HealthBarRenderer& operator=(const HealthBarRenderer&) = delete;

    // health: 0..100. Call once per frame.
    void render(int health);

    // Optional extras
    void setPosition(float x, float y) { position = {x, y}; }   // pixels from top-left
    void setScale(float s) { scale = s; }
    void setRoundsWon(int rounds) { roundsWon = rounds; }       // 0..2
    void setName(const std::string& name, const std::string& ttfPath);

private:
    void drawBar(const glm::mat4& proj, float x, float y, float w, float h,
                 const glm::vec3& top, const glm::vec3& bottom);
    void drawPortrait(const glm::mat4& proj);
    void drawName(const glm::mat4& proj);

    Shader barShader;
    Shader portraitShader;
    Shader textShader;

    GLuint quadVAO = 0, quadVBO = 0;
    GLuint textVAO = 0, textVBO = 0;
    GLuint portraitTex = 0, fontTex = 0;
    GLsizei textVertexCount = 0;

    glm::vec3 uvScale{1.0f};
    glm::vec2 position{20.0f, 20.0f};
    float scale = 1.0f;
    int roundsWon = 0;

    float trail = 1.0f;   // lagging "damage" bar
    std::chrono::steady_clock::time_point lastTime;
};