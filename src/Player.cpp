#include "Player.h"

Player::Player()
{
    hp=10;
    coins=0;
    attack=3;
    damage=3;
    diffucultyLevel=1;

    Texture tPlayer;
    tPlayer.loadFromFile("textures/player1.png");
    tPlayer.setSmooth(true);
    sprite.setTexture(tPlayer);
    sprite.setScale(0.3,0.3);

    bJump.loadFromFile("sound/jump.ogg");
    sdJump.setBuffer(bJump);
}

void Player::playerInfo(string playerName)
{
    name=playerName;
    string path="save/"+name+".mmgsave";
    ifstream fin(path);
    if(fin)
    {
        fin>>hp;
        fin>>coins;
        fin>>attack;
        fin>>damage;
        fin>>diffucultyLevel;
        fin.clear();
        fin.close();
    }
    else
    {
        hp=10;
        coins=0;
        attack=3;
        damage=3;
        diffucultyLevel=1;
        ofstream fout(path);
        fout<<hp<<"\n";
        fout<<coins<<"\n";
        fout<<attack<<"\n";
        fout<<damage<<"\n";
        fout<<diffucultyLevel<<"\n";
        fout.close();
    }
}

void Player::jump()
{
    sdJump.play();
    speed-=50;
    if(speed<-50) speed=-50;
}

Player::~Player()
{
    //dtor
}
