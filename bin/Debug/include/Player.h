#ifndef PLAYER_H
#define PLAYER_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <stdlib.h>
#include <iostream>
#include <windows.h>
#include <cmath>
#include <fstream>
#include <string>

using namespace sf;
using namespace std;

class Player
{
    public:
        Player();
        int speed=0;
        int hp;
        int coins;
        int damage;
        int attack;
        int diffucultyLevel=0;
        string name="";
        Sprite sprite;

        SoundBuffer bJump;
        Sound sdJump;

        void jump();
        void playerInfo(string playerName);

        virtual ~Player();

    protected:

    private:
};

#endif // PLAYER_H
