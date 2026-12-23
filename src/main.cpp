#include <iostream>

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "renderer/BackgroundRenderer.h"
#include "CharacterAnimation.h"
#include "PlayerState.h"
#include "Game.h"

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
glViewport(0, 0, width, height);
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
    Player player;
    AnimationManager animationManager;
    CharacterAnimation playerAnimation(window, &animationManager, player);
    PlayerState playerState(window, &animationManager, &playerAnimation, player);
    Game game(player);
    // game.player1 = player;
    Skeleton skeleton;
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    while (!glfwWindowShouldClose(window))
    {
        glClear(
            GL_COLOR_BUFFER_BIT |
            GL_DEPTH_BUFFER_BIT
        );
        playerState.updateState();
        playerAnimation.updateFrame();
        game.calculateAlpha();
        std::cout << player.playerPosition.absPosition << std::endl;
        bgRenderer.render(player.playerPosition.delta, 1.0f - player.alphaM);
        
        playerAnimation.getRenderer()->renderFrame(
            player.currentRelFrame,
            skeleton,
            player.idleFrame,
            player.alphaM
        );
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    std::cout << "Main loop ended\n";
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}

