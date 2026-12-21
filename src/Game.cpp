#include "Game.h"
#include <stdlib.h>
#include "algorithm"

Game::Game(Player& player1):
player1(player1),
player2(player1)
{}

float smoothstep(float edge0, float edge1, float x)
{
    float t = std::clamp((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

void Game::calculateAlpha(){
    float pos = player1.playerPosition.absPosition;
    float fadeIn = 1.0f - smoothstep(136.331f, 180.0f, pos);
    float fadeOut = smoothstep(727.0f, 771.517f, pos);
    player1.alphaM = std::max(fadeIn, fadeOut);
}