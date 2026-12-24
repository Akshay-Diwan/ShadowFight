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
    Player player1;
    player1.capsules = capsules;
    AnimationManager animationManager1;
    CharacterAnimation playerAnimation1(window, &animationManager1, player1);
    PlayerState playerState1(window, &animationManager1, &playerAnimation1, player1);
    Player player2;
    player2.towardsRight = true;
    player2.capsules = capsules;
    AnimationManager animationManager2;
    CharacterAnimation playerAnimation2(window, &animationManager2, player2);
    PlayerState playerState2(window, &animationManager2, &playerAnimation2, player2);

    
    Game game(player1, player2);
    // game.player1 = player;
    Skeleton skeleton;
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    while (!glfwWindowShouldClose(window))
    {
        glClear(
            GL_COLOR_BUFFER_BIT |
            GL_DEPTH_BUFFER_BIT
        );
        playerState1.updateState();
        playerState2.updateState();
        playerAnimation1.updateFrame();
        playerAnimation2.updateFrame();
        game.calculateAlpha();
        // std::cout << player1.playerPosition.absPosition << std::endl;
        // std::cout << "Z : " <<  player1.idleFrame.nodes[18].z << std::endl;
        bgRenderer.render(player1.playerPosition.delta, 1.0f - player1.alphaM);
        
        playerAnimation1.getRenderer()->renderFrame(
            player1.currentRelFrame,
            skeleton,
            player1.idleFrame,
            player1.alphaM,
            player1.capsules,
            player1.towardsRight != player1.facingScreen
        );
        playerAnimation2.getRenderer()->renderFrame(
            player2.currentRelFrame,
            skeleton,
            player2.idleFrame,
            player2.alphaM,
            player2.capsules,
            player2.towardsRight != player2.facingScreen
        );
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    std::cout << "Main loop ended\n";
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}

