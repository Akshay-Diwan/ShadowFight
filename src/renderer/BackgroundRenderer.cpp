#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "renderer/BackgroundRenderer.h"
#include <iostream>
#include "algorithm"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "Asset.h"

BackgroundRenderer::BackgroundRenderer()
    : bgShader("background")
{
    std::cout << "[BG] Shader initialized\n";

    setupQuad();
    std::cout << "[BG] Quad initialized\n";

    projection = glm::ortho(
        0.0f, 1280.0f,
        0.0f, 720.0f,
        -1.0f, 1.0f
    );

    std::cout << "[BG] Loading layer 1\n";
    auto path = getAssetPath("dojo_bg.png");

    std::cout << "[BG] Resolved path: "
          << path.string() << std::endl;

    std::cout << "[BG] File exists: "
          << std::filesystem::exists(path) << std::endl;
    addLayer(
        getAssetPath("dojo_bg.png").string(),
        {0, 0}, {2164, 720},
        1.0f, 0.0f
    );

    std::cout << "[BG] Loading layer 2\n";

    addLayer(
        getAssetPath("dojo_atlas_layer2.png").string(),
        {0, 0}, {2164, 720},
        1.0f, 1.0f
    );

    std::cout << "[BG] Loading layer 3\n";

    addLayer(
        getAssetPath("dojo_atlas_layer3_bar_left.png").string(),
        {103, 0}, {103, 720},
        1.0f, 1.0f
    );

    std::cout << "[BG] Loading layer 4\n";

    addLayer(
        getAssetPath("dojo_atlas_layer3_floor.png").string(),
        {170, 0}, {2164, 110},
        1.0f, 1.0f, true
    );

    std::cout << "[BG] Constructor completed\n";
}

BackgroundRenderer::~BackgroundRenderer()
{
    for (const auto& layer : layers)
    {
        if (layer.textureID != 0)
            glDeleteTextures(1, &layer.textureID);
    }

    if (VBO != 0)
        glDeleteBuffers(1, &VBO);

    if (VAO != 0)
        glDeleteVertexArrays(1, &VAO);
}


void BackgroundRenderer::setupQuad()
{
    float vertices[] = {
        // Position       // UV
        0.0f, 0.0f,       0.0f, 0.0f,
        1.0f, 0.0f,       1.0f, 0.0f,
        1.0f, 1.0f,       1.0f, 1.0f,

        0.0f, 0.0f,       0.0f, 0.0f,
        1.0f, 1.0f,       1.0f, 1.0f,
        0.0f, 1.0f,       0.0f, 1.0f
    };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(vertices),
        vertices,
        GL_STATIC_DRAW
    );

    glVertexAttribPointer(
        0, 2, GL_FLOAT, GL_FALSE,
        4 * sizeof(float), (void*)0
    );

    glEnableVertexAttribArray(0);

    glVertexAttribPointer(
        1, 2, GL_FLOAT, GL_FALSE,
        4 * sizeof(float),
        (void*)(2 * sizeof(float))
    );

    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
    
    
    float repVertices[] = {
        0.0f, 0.0f,       0.0f, 0.0f,
        1.0f, 0.0f,       5.0f, 0.0f,
        1.0f, 1.0f,       5.0f, 1.0f,

        0.0f, 0.0f,       0.0f, 0.0f,
        1.0f, 1.0f,       5.0f, 1.0f,
        0.0f, 1.0f,       0.0f, 1.0f
    };

    glGenVertexArrays(1, &repVAO);
    glGenBuffers(1, &repVBO);

    glBindVertexArray(repVAO);

    glBindBuffer(GL_ARRAY_BUFFER, repVBO);
    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(repVertices),
        repVertices,
        GL_STATIC_DRAW
    );

    // Position attribute
    glVertexAttribPointer(
        0, 2, GL_FLOAT, GL_FALSE,
        4 * sizeof(float), (void*)0
    );

    glEnableVertexAttribArray(0);

    glVertexAttribPointer(
        1, 2, GL_FLOAT, GL_FALSE,
        4 * sizeof(float),
        (void*)(2 * sizeof(float))
    );
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    
}



GLuint BackgroundRenderer::loadTexture(
    const std::string& path, bool repeat)
{
    int width, height, channels;

    stbi_set_flip_vertically_on_load(true);

    unsigned char* data = stbi_load(
        path.c_str(),
        &width,
        &height,
        &channels,
        0
    );

    if (!data)
        throw std::runtime_error(
            "Failed to load background: " + path
        );

    GLenum format = GL_RGBA;

    if (channels == 3)
        format = GL_RGB;
    else if (channels == 1)
        format = GL_RED;

    GLuint texture;
    glGenTextures(1, &texture);

    glBindTexture(GL_TEXTURE_2D, texture);

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        format,
        width,
        height,
        0,
        format,
        GL_UNSIGNED_BYTE,
        data
    );

    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_WRAP_S,
        repeat? GL_REPEAT : GL_CLAMP_TO_EDGE 
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_WRAP_T,
        repeat? GL_REPEAT : GL_CLAMP_TO_EDGE
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MIN_FILTER,
        GL_LINEAR_MIPMAP_LINEAR
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MAG_FILTER,
        GL_LINEAR
    );

    stbi_image_free(data);

    return texture;
}

void BackgroundRenderer::addLayer(
    const std::string& imagePath,
    const glm::vec2& position,
    const glm::vec2& size,
    float opacity,
    float parallaxFactor,
    bool repeat
)
{
    BackgroundLayer layer;

    layer.textureID = loadTexture(imagePath, repeat);
    layer.position = position;
    layer.size = size;
    layer.opacity = opacity;
    layer.parallaxFactor = parallaxFactor;
    layer.repeat = repeat;
    layers.push_back(layer);
}


void BackgroundRenderer::render(float delta, float alphaB)
{ 
    // std::cout << offset << std::endl;
    bgShader.use();
    glEnable(GL_BLEND);
    glBlendFunc(
        GL_SRC_ALPHA,
        GL_ONE_MINUS_SRC_ALPHA
    );

    glDisable(GL_DEPTH_TEST);

    glActiveTexture(GL_TEXTURE0);

    bgShader.setInt("backgroundTexture", 0);

    bgShader.setMat4(
        "uProjection",
        projection
    );

    glBindVertexArray(VAO);

    for (const auto& layer : layers)
    {
        if (!layer.visible)
            continue;
        // float offsetX = std::min(771.517f, std::max(136.331f, offset));
        offsetX += (alphaB * delta);
        // float offsetX = offset.x;
        glm::vec2 renderedPosition = glm::vec2(layer.position.x - (offsetX * layer.parallaxFactor), layer.position.y);

        glm::mat4 model(1.0f);

        model = glm::translate(
            model,
            glm::vec3(renderedPosition, 0.0f)
        );

        model = glm::scale(
            model,
            glm::vec3(layer.size, 1.0f)
        );

        bgShader.setMat4("uModel", model);

        bgShader.setFloat(
            "opacity",
            layer.opacity
        );

        glBindTexture(
            GL_TEXTURE_2D,
            layer.textureID
        );
        if(layer.repeat){
            glBindVertexArray(repVAO);

        }
        else {
            glBindVertexArray(VAO);
        }
        glDrawArrays(
            GL_TRIANGLES,
            0,
            6
        );
    }
    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
}
