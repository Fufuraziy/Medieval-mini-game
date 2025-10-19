#ifndef GAME_H
#define GAME_H

#include <Player.h>
#include <stdlib.h>
#include <iostream>
#include <windows.h>
#include <cmath>
#include <fstream>
#include <string>
#include <random>
#include <time.h>
#include <vector>


class Game : public Player
{
    public:
        Game();
        virtual ~Game();

    protected:

    private:
        bool isShoot=false;
        bool isDrop=false;
        bool isCasino=false;
        bool isPause=false;
        bool isCastle=false;
        bool isGuide=false;
        int cd=80;
        int start_cd=0;
        int volume=50;

        string playerName="";

        mt19937 engine;

        Player player;

        Sprite sCursor;
        Sprite sBackground;
        Sprite sUp;
        Sprite sButtonShoot;
        Sprite sButtonDrop;
        Sprite sButtonCasino;
        Sprite sGuide;

        Text txtHp;
        Text txtCoins;
        Text txtSave;
        Text txtName;
        Text txtPause;
        Text txtStart;
        Font aqum;

        Music mBackground;
        Music mFight;
        Music mDrop;
        Music mShoot;

        SoundBuffer bLose, bWin;
        Sound sdLose, sdWin;

        void openStore(RenderWindow &window);
        void dropChallenge(RenderWindow &window);
        void fightChallenge(RenderWindow &window);
        void shootChallenge(RenderWindow &window);
        void finalChallenge(RenderWindow &window);
        void casino(RenderWindow &window);
        void say(RenderWindow &window, string strPlayer, string strSoldier, string strContinue, int backCastle);
        void castle(RenderWindow &window);
        bool isCollide(Sprite s1, Sprite s2);
        void save();
        void menu(RenderWindow &window);
        void choosePlayer(RenderWindow &window);
        void update(RenderWindow &window);
        void start(RenderWindow &window);
        void play(RenderWindow &window);
};

#endif // GAME_H
