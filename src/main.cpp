#include <iostream>

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "renderer/BackgroundRenderer.h"
#include "CharacterAnimation.h"
#include "PlayerState.h"
#include "Game.h"
#include "KeyMap.h"
#include "AttackDefenseMap.h"
#include "renderer/HealthBarRenderer.h"
#include "Asset.h"

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
glViewport(0, 0, width, height);
}
void defaultDamageMap(Player& player) {
    // Punches
    player.damageMap[AnimationState::PUNCH] = 10;
    player.damageMap[AnimationState::LOW_PUNCH] = 10;
    // player.damageMap[AnimationState::DOUBLE_PUNCH] = 14;
    player.damageMap[AnimationState::HEAVY_PUNCH] = 20;
    player.damageMap[AnimationState::SPIN_PUNCH] = 22;
    player.damageMap[AnimationState::UPPER_CUT] = 24;

    // Kicks
    player.damageMap[AnimationState::SWEEP] = 11;
    player.damageMap[AnimationState::DODGE_KICK] = 13;
    player.damageMap[AnimationState::KICK] = 15;
    player.damageMap[AnimationState::FRONT_KICK] = 15;
    player.damageMap[AnimationState::SHORT_JUMP_KICK] = 17;
    player.damageMap[AnimationState::REVERSE_DODGE_KICK] = 18;
    player.damageMap[AnimationState::BACK_KICK] = 21;
    player.damageMap[AnimationState::FRONT_JUMP_KICK] = 22;
    player.damageMap[AnimationState::AXE_JUMP_KICK] = 25;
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

    AttackDefenseMap::GetInstance().PopulateAnimationSystem();
    
    BackgroundRenderer bgRenderer;
    std::cout << "Created bgRenderer" << std::endl;
    HealthBarRenderer healthbarRenderer1(getAssetPath("shadow.png").string());
    std::cout << "Created healthRenderer1" << std::endl;
    healthbarRenderer1.setName("Chandransh", getAssetPath("font.TTF").string());
    HealthBarRenderer healthbarRenderer2(getAssetPath("shadow.png").string(), true);
    std::cout << "Created healthRenderer2" << std::endl;
    healthbarRenderer2.setName("Aniket", getAssetPath("font.TTF").string());


    Player player1(capsules);
    player1.playerPosition.rootOffset = -231.845f;
    player1.playerPosition.absPosition = -231.845f;
    player1.towardsRight = true;
    player1.keySet = PLAYER_1_KEYS;
    std::cout << "Created player1" << std::endl;
    AnimationManager animationManager1;
    std::cout << "Created animationManager1" << std::endl;

    CharacterAnimation playerAnimation1(window, &animationManager1, player1);
    std::cout << "Created playerAnimation1" << std::endl;
    PlayerState playerState1(window, &animationManager1, &playerAnimation1, player1);
    
    Player player2(capsules);
    player2.playerPosition.rootOffset = 231.845f;
    player2.playerPosition.absPosition = 231.845f;
    player2.towardsRight = false;
    player2.keySet = PLAYER_2_KEYS;
    defaultDamageMap(player1);
    defaultDamageMap(player2);

    AnimationManager animationManager2;
    CharacterAnimation playerAnimation2(window, &animationManager2, player2);
    std::cout << "Created playerAnimation2" << std::endl;

    PlayerState playerState2(window, &animationManager2, &playerAnimation2, player2);
    for(Capsule* capsule : player1.hurtCapsules){
        std::cout << (*capsule).edgeName << std::endl;
    }
    
    Game game(player1, player2);
    Skeleton skeleton;
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    std::cout << "Starting loop!" << std::endl;

    while (!glfwWindowShouldClose(window))
    {
        glClear(
            GL_COLOR_BUFFER_BIT |
            GL_DEPTH_BUFFER_BIT
        );
        AttackSystemResponse response = game.checkForAttacks();
        if(response.attacking) {
            std::cout << "Attack detected!" << std::endl;
        }
        if(response.beingAttacked == &player1) playerState1.attackedBy = player2.animationState;
        if(response.beingAttacked == &player2) playerState2.attackedBy = player1.animationState;
        
        playerState1.updateState(player2.playerPosition.rootOffset > player1.playerPosition.rootOffset, response.beingAttacked == &player1, response.damage);
        playerState2.updateState(player1.playerPosition.rootOffset > player2.playerPosition.rootOffset, response.beingAttacked == &player2, response.damage);
        playerAnimation1.updateFrame();
        playerAnimation2.updateFrame();
        game.calculateAlpha();

        bgRenderer.render(player1.playerPosition.delta, 1.0f - player1.alphaM);
        
        playerAnimation1.getRenderer()->renderFrame(
            player1.currentRelFrame,
            skeleton,
            player1.idleFrame,
            player1
        );
        
        playerAnimation2.getRenderer()->renderFrame(
            player2.currentRelFrame,
            skeleton,
            player2.idleFrame,
            player2
        );
        healthbarRenderer1.render(player1.hp);
        healthbarRenderer2.render(player2.hp);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    std::cout << "Main loop ended\n";
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
