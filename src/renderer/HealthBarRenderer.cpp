#include "renderer/HealthBarRenderer.h"
#define STB_TRUETYPE_IMPLEMENTATION
#include "stb_truetype.h"
#include <algorithm>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <vector>
#include <glm/gtc/matrix_transform.hpp>
#include "stb_image.h"

namespace
{
    // Layout in HUD units (1 unit = 1 pixel at scale 1)
    constexpr float RADIUS    = 72.0f;
    constexpr float BAR_X     = 120.0f;
    constexpr float BAR_W     = 300.0f;
    constexpr float HEALTH_Y  = 52.0f;
    constexpr float HEALTH_H  = 11.0f;
    constexpr float ROUND_Y   = 66.0f;
    constexpr float ROUND_H   = 10.0f;
    constexpr float SKEW      = 7.0f;

    constexpr int   ATLAS     = 512;
    constexpr float BAKE_PX   = 64.0f;
    constexpr float NAME_PX   = 30.0f;
}

HealthBarRenderer::HealthBarRenderer(const std::string& playerImagePath, bool mirrored)
    : barShader("hud_bar"),
      portraitShader("hud_portrait"),
      textShader("hud_text"),
      mirrored(mirrored),
      lastTime(std::chrono::steady_clock::now())
{
    // Unit quad, (0,0) = top-left
    const float quad[] = { 0,0,  1,0,  1,1,   0,0,  1,1,  0,1 };

    glGenVertexArrays(1, &quadVAO);
    glGenBuffers(1, &quadVBO);
    glBindVertexArray(quadVAO);
    glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), nullptr);
    glBindVertexArray(0);

    int w = 0, h = 0, channels = 0;
    stbi_set_flip_vertically_on_load(false);   // we use a top-left origin
    unsigned char* pixels = stbi_load(playerImagePath.c_str(), &w, &h, &channels, 4);
    if (!pixels)
        throw std::runtime_error("Failed to load player image: " + playerImagePath);

    // Aspect-preserving "cover": sample the largest centered square of the source
    // so the circular portrait is filled without stretching.
    const float imageAspect = float(w) / float(h);
    uvScale = imageAspect > 1.0f
        ? glm::vec2(1.0f / imageAspect, 1.0f)   // wide: crop left/right
        : glm::vec2(1.0f, imageAspect);         // tall: crop top/bottom

    glGenTextures(1, &portraitTex);
    glBindTexture(GL_TEXTURE_2D, portraitTex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    stbi_image_free(pixels);
}

HealthBarRenderer::~HealthBarRenderer()
{
    glDeleteTextures(1, &portraitTex);
    glDeleteTextures(1, &fontTex);
    glDeleteBuffers(1, &quadVBO);
    glDeleteBuffers(1, &textVBO);
    glDeleteVertexArrays(1, &quadVAO);
    glDeleteVertexArrays(1, &textVAO);
}

void HealthBarRenderer::setName(const std::string& name, const std::string& ttfPath)
{
    std::ifstream file(ttfPath, std::ios::binary);
    if (!file)
        throw std::runtime_error("Failed to open font: " + ttfPath);
    std::vector<unsigned char> ttf((std::istreambuf_iterator<char>(file)), {});

    std::vector<unsigned char> bitmap(ATLAS * ATLAS);
    stbtt_bakedchar chars[96];   // ASCII 32..127
    if (stbtt_BakeFontBitmap(ttf.data(), 0, BAKE_PX, bitmap.data(),
                             ATLAS, ATLAS, 32, 96, chars) <= 0)
        throw std::runtime_error("Failed to bake font: " + ttfPath);

    std::vector<float> verts;   // x, y, u, v
    float penX = 0.0f, penY = 0.0f;
    const float k = NAME_PX / BAKE_PX;
    for (unsigned char c : name)
    {
        if (c < 32 || c > 127) continue;
        stbtt_aligned_quad q;
        stbtt_GetBakedQuad(chars, ATLAS, ATLAS, c - 32, &penX, &penY, &q, 1);
        const float x0 = q.x0 * k, y0 = q.y0 * k, x1 = q.x1 * k, y1 = q.y1 * k;
        verts.insert(verts.end(), {
            x0, y0, q.s0, q.t0,   x1, y0, q.s1, q.t0,   x1, y1, q.s1, q.t1,
            x0, y0, q.s0, q.t0,   x1, y1, q.s1, q.t1,   x0, y1, q.s0, q.t1 });
    }
    textWidth = penX * k;
    textVertexCount = static_cast<GLsizei>(verts.size() / 4);

    if (!fontTex) glGenTextures(1, &fontTex);
    glBindTexture(GL_TEXTURE_2D, fontTex);
    GLint oldAlign = 4;
    glGetIntegerv(GL_UNPACK_ALIGNMENT, &oldAlign);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, ATLAS, ATLAS, 0, GL_RED, GL_UNSIGNED_BYTE, bitmap.data());
    glPixelStorei(GL_UNPACK_ALIGNMENT, oldAlign);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    if (!textVAO) { glGenVertexArrays(1, &textVAO); glGenBuffers(1, &textVBO); }
    glBindVertexArray(textVAO);
    glBindBuffer(GL_ARRAY_BUFFER, textVBO);
    glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(float), verts.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), nullptr);
    glBindVertexArray(0);
}

void HealthBarRenderer::render(int health)
{
    const float target = std::clamp(health, 0, 100) / 100.0f;

    const auto now = std::chrono::steady_clock::now();
    const float dt = std::chrono::duration<float>(now - lastTime).count();
    lastTime = now;
    // Trail drains slowly after damage, snaps up on healing
    trail = std::max(target, trail - 0.4f * dt);

    // Save the state we change
    const GLboolean depth = glIsEnabled(GL_DEPTH_TEST);
    const GLboolean cull  = glIsEnabled(GL_CULL_FACE);
    const GLboolean blend = glIsEnabled(GL_BLEND);
    GLint srcRGB, dstRGB, srcA, dstA;
    glGetIntegerv(GL_BLEND_SRC_RGB, &srcRGB);
    glGetIntegerv(GL_BLEND_DST_RGB, &dstRGB);
    glGetIntegerv(GL_BLEND_SRC_ALPHA, &srcA);
    glGetIntegerv(GL_BLEND_DST_ALPHA, &dstA);

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    GLint vp[4];
    glGetIntegerv(GL_VIEWPORT, vp);
    glm::mat4 proj = glm::ortho(0.0f, float(vp[2]), float(vp[3]), 0.0f);
    const float anchorX = mirrored ? vp[2] - position.x : position.x;
    proj = glm::translate(proj, glm::vec3(anchorX, position.y, 0.0f));
    const glm::mat4 textProj = glm::scale(proj, glm::vec3(scale, scale, 1.0f));
    // Negative x scale flips bars and portrait (culling is already off)
    proj = glm::scale(proj, glm::vec3(mirrored ? -scale : scale, scale, 1.0f));

    const glm::vec3 outline(0.08f, 0.05f, 0.04f);
    const glm::vec3 empty(0.17f, 0.11f, 0.10f);
    const glm::vec3 orangeTop(0.95f, 0.48f, 0.14f), orangeBot(0.70f, 0.24f, 0.07f);

    // Health bar: outline, background, damage trail, fill
    barShader.use();
    drawBar(proj, BAR_X - 2, HEALTH_Y - 2, BAR_W + 4, HEALTH_H + 4, outline, outline);
    drawBar(proj, BAR_X, HEALTH_Y, BAR_W, HEALTH_H, empty, empty);
    drawBar(proj, BAR_X, HEALTH_Y, BAR_W * trail, HEALTH_H,
            {1.0f, 0.85f, 0.55f}, {0.9f, 0.7f, 0.4f});
    drawBar(proj, BAR_X, HEALTH_Y, BAR_W * target, HEALTH_H, orangeTop, orangeBot);

    // Lower strip: white section plus two round markers
    const float whiteW = 170.0f, segW = 62.0f, gap = 4.0f;
    drawBar(proj, BAR_X - 2, ROUND_Y - 2, whiteW + 2 * (segW + gap) + 4, ROUND_H + 4, outline, outline);
    drawBar(proj, BAR_X, ROUND_Y, whiteW, ROUND_H, {1.0f, 0.97f, 0.93f}, {0.84f, 0.78f, 0.74f});
    for (int i = 0; i < 2; ++i)
    {
        const float x = BAR_X + whiteW + gap + i * (segW + gap);
        const bool won = i < roundsWon;
        drawBar(proj, x, ROUND_Y, segW, ROUND_H, won ? orangeTop : empty, won ? orangeBot : empty);
    }

    if (textVertexCount > 0) drawName(textProj);   // never mirrored
    drawPortrait(proj);   // last, so it covers the bar starts

    glBindVertexArray(0);
    if (depth) glEnable(GL_DEPTH_TEST);
    if (cull)  glEnable(GL_CULL_FACE);
    if (!blend) glDisable(GL_BLEND);
    glBlendFuncSeparate(srcRGB, dstRGB, srcA, dstA);
}

void HealthBarRenderer::drawBar(const glm::mat4& proj, float x, float y, float w, float h,
                                const glm::vec3& top, const glm::vec3& bottom)
{
    if (w <= 0.0f) return;
    barShader.setMat4("uProjection", proj);
    barShader.setVec3("uPos", x, y, 0.0f);
    barShader.setVec3("uSize", w, h, 0.0f);
    barShader.setFloat("uSkew", SKEW * h / HEALTH_H);
    barShader.setVec3("uTopColor", top.r, top.g, top.b);
    barShader.setVec3("uBottomColor", bottom.r, bottom.g, bottom.b);
    glBindVertexArray(quadVAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
}

void HealthBarRenderer::drawPortrait(const glm::mat4& proj)
{
    portraitShader.use();
    portraitShader.setMat4("uProjection", proj);
    portraitShader.setVec3("uPos", 0.0f, 0.0f, 0.0f);
    portraitShader.setVec3("uSize", 2 * RADIUS, 2 * RADIUS, 0.0f);
    // Zoom shrinks the sampled window; clamp its center so it never leaves the image.
    const glm::vec2 scale = uvScale / portraitZoom;
    const glm::vec2 half = scale * 0.5f;
    const glm::vec2 center = glm::clamp(uvCenter, half, glm::vec2(1.0f) - half);
    portraitShader.setVec3("uUvScale", scale.x, scale.y, 0.0f);
    portraitShader.setVec3("uUvCenter", center.x, center.y, 0.0f);
    portraitShader.setInt("uImage", 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, portraitTex);
    glBindVertexArray(quadVAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
}

void HealthBarRenderer::drawName(const glm::mat4& proj)
{
    textShader.use();
    textShader.setMat4("uProjection", proj);
    textShader.setInt("uFont", 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, fontTex);
    glBindVertexArray(textVAO);

    const float x = mirrored ? -(160.0f + textWidth) : 160.0f, baseline = 42.0f;
    textShader.setVec3("uOffset", x + 2, baseline + 2, 0.0f);   // shadow
    textShader.setVec3("uColor", 0.1f, 0.05f, 0.03f);
    glDrawArrays(GL_TRIANGLES, 0, textVertexCount);
    textShader.setVec3("uOffset", x, baseline, 0.0f);
    textShader.setVec3("uColor", 0.98f, 0.83f, 0.52f);
    glDrawArrays(GL_TRIANGLES, 0, textVertexCount);
}