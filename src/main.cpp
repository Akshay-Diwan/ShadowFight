#include <iostream>

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "renderer/BackgroundRenderer.h"
#include "CharacterAnimation.h"
#include "PlayerState.h"

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
glViewport(0, 0, width, height);
}
glm::vec2 player1Position;
glm::vec2 player1Offset = glm::vec2(0, 0);
glm::vec2 player2Position;
glm::vec2 player2Offset = glm::vec2(0, 0);
glm::vec2 defaultPosition;
void setPlayer1Posititon(float x, float y, bool isOffset){
    if(isOffset){
        player1Offset += glm::vec2(x, y);
    }
    else {
        player1Position = player1Offset + glm::vec2(x - defaultPosition.x, y);
    }
    // std::cout << player1Position.x << std::endl;
}
glm::vec2 getPlayer1Position(){
    return player1Position;
}
void setPlayer2Posititon(float x, float y){
    player2Position = glm::vec2(x, y);
}
int main()
{
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW\n";
        return -1;
    }
    glfwWindowHint(
        GLFW_CONTEXT_VERSION_MAJOR,
        3
    );
    glfwWindowHint(
        GLFW_CONTEXT_VERSION_MINOR,
        3
    );
    glfwWindowHint(
        GLFW_OPENGL_PROFILE,
        GLFW_OPENGL_CORE_PROFILE
    );

    GLFWwindow* window =
        glfwCreateWindow(
            1280,
            720,
            "Shadow Fight Renderer",
            nullptr,
            nullptr
        );
    glfwSetWindowAspectRatio(window, 16, 9);
    if (!window)
    {
        std::cerr << "Failed to create window\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD\n";
        return -1;
    }

    std::cout
        << "OpenGL: "
        << glGetString(GL_VERSION)
        << '\n';


    
    BackgroundRenderer bgRenderer;
    AnimationPlayer player;
    CharacterAnimation playerAnimation(window, &player);
    defaultPosition = glm::vec2(playerAnimation.getIdle().nodes[18].x, playerAnimation.getIdle().nodes[18].y);
    PlayerState playerState(window, &player, &playerAnimation);
    playerAnimation.getRenderer()->setCOMPosition = setPlayer1Posititon;
    playerAnimation.getRenderer()->getCOMPosition = getPlayer1Position;
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    while (!glfwWindowShouldClose(window))
    {
        glClear(
            GL_COLOR_BUFFER_BIT |
            GL_DEPTH_BUFFER_BIT
        );
        playerState.updateState();
        bgRenderer.render(player1Position);
        playerAnimation.updateFrame();
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    std::cout << "Main loop ended\n";
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}

