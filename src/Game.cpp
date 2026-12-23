#include "Game.h"
#include <stdlib.h>
#include "iostream"
#include "algorithm"

Game::Game(Player& player1):
player1(player1),
player2(player1)
{}

Game::Game(Player& player1, Player& player2):
player1(player1),
player2(player2)
{}

float smoothstep(float edge0, float edge1, float x)
{
    // float t = std::clamp((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
    float m = (2 * x - (edge1 + edge0)) / (edge1 - edge0);
    float t = std::clamp(std::abs(m), 0.0f, 1.0f);
    return t;
}

void Game::calculateAlpha(){
    float pos = player1.playerPosition.absPosition;
    // if(pos > 958.721f){
    //     float availableSpace = (958.721 - player1.playerPosition.rootOffset);
    //     player1.alphaM = availableSpace / (player1.playerPosition.absPosition - player1.playerPosition.rootOffset);
    //     return;
    // }
    // if( pos < -302.435f){
    //     float availableSpace = (player1.playerPosition.rootOffset + 302.435);
    //     player1.alphaM = availableSpace / (player1.playerPosition.rootOffset - player1.playerPosition.absPosition);
    //     return;
    // }
    // player1.alphaM = smoothstep(247.136f, 600.434f, pos);
    player1.alphaM = 1;
    player2.alphaM = 1;
    // std::cout << "alphaM : " << player1.alphaM << std::endl;
}