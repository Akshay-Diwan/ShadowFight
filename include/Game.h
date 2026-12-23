#pragma once
#include "Player.h"
class Game{
    public:
        Game(Player& player1);
        Game(Player& player1, Player& player2);
        Player& player1;
        Player& player2;
        float backgroundOffsetX = 0;
        void calculateAlpha();
};
