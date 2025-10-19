#include "Game.h"

const float pi=3.14159265;

Game::Game()
{
    RenderWindow window(VideoMode::getDesktopMode(),"Medieval Mini Game",Style::Default);
    window.setFramerateLimit(60);
    window.setMouseCursorVisible(false);

    Texture tBackground;
    Texture tCursor;
    Texture tButtonDrop;
    Texture tButtonShoot;
    Texture tButtonCasino;
    Texture tUp;
    Texture tPlayer;
    Texture tGuide;

    tBackground.loadFromFile("textures/back.jpg");
    tBackground.setSmooth(true);
    tCursor.loadFromFile("textures/cursor.png");
    tCursor.setSmooth(true);
    tButtonDrop.loadFromFile("textures/button_drop.png");
    tButtonDrop.setSmooth(true);
    tButtonShoot.loadFromFile("textures/button_shoot.png");
    tButtonShoot.setSmooth(true);
    tButtonCasino.loadFromFile("textures/button_casino.png");
    tButtonCasino.setSmooth(true);
    tUp.loadFromFile("textures/up.png");
    tUp.setSmooth(true);
    tGuide.loadFromFile("textures/guide_common.jpg");
    tGuide.setSmooth(true);
    tPlayer.loadFromFile("textures/player1.png");
    tPlayer.setSmooth(true);

    sBackground.setTexture(tBackground);
    sCursor.setTexture(tCursor);
    sButtonShoot.setTexture(tButtonShoot);
    sButtonDrop.setTexture(tButtonDrop);
    sButtonCasino.setTexture(tButtonCasino);
    sUp.setTexture(tUp);
    sGuide.setTexture(tGuide);

    player.sprite.setTexture(tPlayer);

    sBackground.setPosition(0,0);
    sBackground.setScale(1920/2500.0,1080/1214.0);

    sGuide.setPosition(300,100);

    sUp.setScale(1920/644.0,1);
    sUp.setPosition(0,0);

    sButtonShoot.setPosition(150,450);
    sButtonShoot.setScale(0.2,0.2);
    sButtonDrop.setPosition(1200,450);
    sButtonDrop.setScale(0.2,0.2);
    sButtonCasino.setPosition(1600,400);
    sButtonCasino.setScale(0.4,0.4);

    aqum.loadFromFile("fonts/Aqum 2 Classic.otf");

    txtStart.setFont(aqum);
    txtStart.setPosition(300,1000);
    txtStart.setCharacterSize(35);
    txtStart.setFillColor(Color::Black);
    txtStart.setString("now i don't have any money and place to go...");

    txtCoins.setFont(aqum);
    txtCoins.setPosition(50,10);
    txtCoins.setCharacterSize(35);
    txtCoins.setFillColor(Color::Black);

    txtHp.setFont(aqum);
    txtHp.setPosition(300,10);
    txtHp.setCharacterSize(35);
    txtHp.setFillColor(Color::Black);

    txtName.setFont(aqum);
    txtName.setPosition(1000,10);
    txtName.setCharacterSize(35);
    txtName.setFillColor(Color::Black);

    txtSave.setFont(aqum);
    txtSave.setPosition(700,10);
    txtSave.setString("Game saved!");
    txtSave.setCharacterSize(35);
    txtSave.setFillColor(Color(23, 78, 99));

    txtPause.setFont(aqum);
    txtPause.setPosition(600,400);
    txtPause.setString("Game paused");
    txtPause.setCharacterSize(100);
    txtPause.setFillColor(Color::Black);
    txtPause.setOutlineColor(Color::White);
    txtPause.setOutlineThickness(5);

    engine.seed(time(nullptr));
    string path="music/back"+to_string(engine()%2+1)+".ogg";
    mBackground.openFromFile(path);
    mBackground.setVolume(volume);
    mBackground.setLoop(true);

    mFight.openFromFile("music/fight.ogg");
    mFight.setVolume(50.f);
    mFight.setLoop(true);

    mDrop.openFromFile("music/drop.ogg");
    mDrop.setVolume(50.f);
    mDrop.setLoop(true);

    mShoot.openFromFile("music/shoot.ogg");
    mShoot.setVolume(50.f);
    mShoot.setLoop(true);

    bLose.loadFromFile("sound/lose.ogg");
    bWin.loadFromFile("sound/win.ogg");

    sdLose.setBuffer(bLose);
    sdWin.setBuffer(bWin);

    play(window);
}

bool Game::isCollide(Sprite s1, Sprite s2)
{
    return s1.getGlobalBounds().intersects(s2.getGlobalBounds());
}

void Game::save()
{
    string path="save/"+player.name+".mmgsave";
    ofstream fout(path);
    fout<<player.hp<<"\n";
    fout<<player.coins<<"\n";
    fout<<player.attack<<"\n";
    fout<<player.damage<<"\n";
    fout<<player.diffucultyLevel<<"\n";
    fout.close();
}

void Game::fightChallenge(RenderWindow &window)
{
    int monster_hp=30+3*(player.diffucultyLevel-1);
    bool isGuide_temp=false;

    Texture tMonster;
    Texture tSword;
    Texture tGFight;
    tMonster.loadFromFile("textures/dragon.png");
    tMonster.setSmooth(true);
    tSword.loadFromFile("textures/wood_sword.png");
    tSword.setSmooth(true);
    tGFight.loadFromFile("textures/guide_fight.jpg");
    tGFight.setSmooth(true);

    Sprite sMonster;
    Sprite sSword;
    Sprite sGFight;

    sMonster.setTexture(tMonster);
    sMonster.setScale(0.4,0.4);
    sMonster.setPosition(500+engine()%1000,300);

    sGFight.setTexture(tGFight);
    sGFight.setPosition(300,200);

    Sprite sPlayer=player.sprite;
    sPlayer.setPosition(sPlayer.getPosition().x,790);
    sSword.setTexture(tSword);
    sSword.setScale(0.1,0.1);
    sSword.setPosition(Vector2f(sPlayer.getPosition().x+10,sPlayer.getPosition().y+10));

    Text txtMHp;
    txtMHp.setFont(aqum);
    txtMHp.setPosition(1200,300);
    txtMHp.setCharacterSize(50);
    txtMHp.setFillColor(Color::Blue);
    txtMHp.setOutlineColor(Color::Black);
    txtMHp.setOutlineThickness(3);

    mBackground.pause();
    mFight.setVolume(volume);
    mFight.play();

    SoundBuffer bDamage, bSword1, bSword2;
    bDamage.loadFromFile("sound/damage.ogg");
    bSword1.loadFromFile("sound/sword_1.ogg");
    bSword2.loadFromFile("sound/sword_2.ogg");

    Sound sdDamage, sdSword1, sdSword2;
    sdDamage.setBuffer(bDamage);
    sdSword1.setBuffer(bSword1);
    sdSword2.setBuffer(bSword2);

    player.speed=0;

    int monster_speed=0;

    while(player.hp>0&&monster_hp>0)
    {
        if(isPause==false){
        if(sPlayer.getPosition().y<790) player.speed+=3;
        else player.speed = 0;

        if(isGuide_temp==false){
        if(sMonster.getPosition().y<700) monster_speed+=3;
        else monster_speed=(engine()%20==0)?(-10):0;

        int mx=(engine()%5==0)?(engine()%40-20):0;

        sMonster.move(mx,monster_speed);
        }

        float xDist=(-sPlayer.getPosition().x+sMonster.getPosition().x);
        if(xDist<-300) xDist=abs(sPlayer.getPosition().x-sMonster.getPosition().x-250);
        float dist=sqrt(xDist*xDist);
        if(sPlayer.getPosition().y<500) dist=1000;

        if(dist<100&&cd>20)
        {
            sdDamage.play();
            player.hp-=player.damage;
            cd=0;
        }

        Event event;
        while (window.pollEvent(event)&&isGuide_temp==false)
        {
            if (event.type == Event::Closed)
            {
                window.close();
                return;
            }
            if(Keyboard::isKeyPressed(Keyboard::Escape))
            {
                window.close();
                return;
            }
            if(Keyboard::isKeyPressed(Keyboard::Right)||Keyboard::isKeyPressed(Keyboard::D)) sPlayer.move(5,0);
            if(Keyboard::isKeyPressed(Keyboard::Left)||Keyboard::isKeyPressed(Keyboard::A)) sPlayer.move(-5,0);
            if((Keyboard::isKeyPressed(Keyboard::Up)||Keyboard::isKeyPressed(Keyboard::W))&&sPlayer.getPosition().y>=790) player.jump();
            if(Keyboard::isKeyPressed(Keyboard::P)) {isPause=true;while(Keyboard::isKeyPressed(Keyboard::P));mFight.pause();}
            if(Keyboard::isKeyPressed(Keyboard::Tab)) isGuide_temp=true;
            if(Keyboard::isKeyPressed(Keyboard::LBracket)||(Keyboard::isKeyPressed(Keyboard::Dash))&&volume>0) volume--;
            if(Keyboard::isKeyPressed(Keyboard::RBracket)||(Keyboard::isKeyPressed(Keyboard::Add))&&volume<100) volume++;
            if(Keyboard::isKeyPressed(Keyboard::Num0)) volume=0;
            if(Mouse::isButtonPressed(Mouse::Left)&&(dist>=100)&&(dist<=150)&&cd>20)
            {
                if(engine()%2==0) sdSword1.play();
                else sdSword2.play();
                monster_hp-=player.attack;
                monster_speed=-30;
                cd=0;
            }
        }
        if(!Keyboard::isKeyPressed(Keyboard::Tab)) isGuide_temp=false;
        if(isGuide_temp==true) player.speed=0;
        sPlayer.move(0,player.speed);

        sSword.setPosition(Vector2f(sPlayer.getPosition().x+35,sPlayer.getPosition().y+70));
        sCursor.setPosition(Vector2f(Mouse::getPosition().x,Mouse::getPosition().y-50));
        txtHp.setString("HP: "+to_string(player.hp));
        txtMHp.setString("Monster HP: "+to_string(monster_hp));

        if(sPlayer.getPosition().x>1900) sPlayer.setPosition(1900,sPlayer.getPosition().y);
        if(sPlayer.getPosition().x<30) sPlayer.setPosition(30,sPlayer.getPosition().y);
        if(sMonster.getPosition().x>1800) sMonster.setPosition(1800,sMonster.getPosition().y);
        if(sMonster.getPosition().x<150) sMonster.setPosition(150,sMonster.getPosition().y);

        cd++;

        mFight.setVolume(volume);

        window.clear();
        window.draw(sBackground);
        window.draw(sPlayer);
        window.draw(sSword);
        window.draw(sMonster);
        window.draw(sUp);
        window.draw(txtHp);
        window.draw(txtCoins);
        window.draw(txtMHp);
        }
        if(isPause==true)
        {
            window.clear();
            window.draw(sBackground);
            if(Keyboard::isKeyPressed(Keyboard::P)) {isPause=false;while(Keyboard::isKeyPressed(Keyboard::P));mFight.play();}
            sCursor.setPosition(Vector2f(Mouse::getPosition()));
            window.draw(txtPause);
        }
        if(isGuide_temp==true) window.draw(sGFight);
        window.draw(sCursor);
        window.display();
    }
    if(monster_hp!=0)
    {
        mFight.stop();

        Text txtLose;
        txtLose.setString("GAME OVER");
        txtLose.setFont(aqum);
        txtLose.setPosition(600,600);
        txtLose.setCharacterSize(100);
        txtLose.setFillColor(Color::Red);

        player.coins=10;
        player.hp=10;
        player.attack=3;
        player.damage=3;
        player.diffucultyLevel=1;
        save();

        window.clear();
        window.draw(txtLose);
        window.display();

        sdLose.play();
        Sleep(5000);
        window.close();
    }
    else
    {
        player.coins+=10;
    }
    mBackground.setVolume(volume);
    mBackground.play();
    mFight.pause();
}

void Game::shootChallenge(RenderWindow &window)
{
    Event event;
    for(int i=0;i<100;i++)
    {
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
                return;
            }
            if(Keyboard::isKeyPressed(Keyboard::Escape))
            {
                window.close();
                return;
            }
        }
        sBackground.setColor(Color(255,255,255,100-i));
        mBackground.setVolume(volume-i*volume/100);
        window.clear();
        window.draw(sBackground);
        window.display();
    }
    sBackground.setColor(Color(255,255,255,255));
    mBackground.setVolume(volume);
    mBackground.pause();

    Texture tTarget;
    tTarget.loadFromFile("textures/pirate_ship.png");
    tTarget.setSmooth(true);
    Sprite sTarget;
    sTarget.setTexture(tTarget);
    sTarget.setScale(0.3,0.3);

    Texture tStone;
    tStone.loadFromFile("textures/stone.png");
    tStone.setSmooth(true);
    Sprite sStone;
    sStone.setTexture(tStone);
    sStone.setScale(0.08,0.08);

    Texture tArrow;
    tArrow.loadFromFile("textures/arrow.png");
    tArrow.setSmooth(true);
    Sprite sArrow;
    sArrow.setTexture(tArrow);
    sArrow.setScale(0.01,0.01);
    sArrow.setOrigin(0,sArrow.getGlobalBounds().height/2);

    Texture tGShoot;
    tGShoot.loadFromFile("textures/guide_shoot.jpg");
    tGShoot.setSmooth(true);
    Sprite sGShoot;
    sGShoot.setTexture(tGShoot);
    sGShoot.setPosition(300,300);

    Texture tBackShoot;
    tBackShoot.loadFromFile("textures/back_shoot.jpg");
    Sprite sBackShoot;
    sBackShoot.setTexture(tBackShoot);
    sBackShoot.setScale(1.4,1.4);

    int score=0;
    int i=0;

    bool isFly=false;
    bool isGuide_temp=false;

    Vector2f stone_speed;

    Sprite sPlayer=player.sprite;
    sPlayer.setPosition(400,700);

    Text txtScore;
    txtScore.setString("Score: "+to_string(score)+"/10");
    txtScore.setFont(aqum);
    txtScore.setPosition(100,100);
    txtScore.setCharacterSize(24);
    txtScore.setFillColor(Color::White);
    txtScore.setOutlineColor(Color::Black);
    txtScore.setOutlineThickness(2);

    Text txtAttempt;
    txtAttempt.setString("Attempt: "+to_string(i)+"/20");
    txtAttempt.setFont(aqum);
    txtAttempt.setPosition(100,150);
    txtAttempt.setCharacterSize(24);
    txtAttempt.setFillColor(Color::White);
    txtAttempt.setOutlineColor(Color::Black);
    txtAttempt.setOutlineThickness(2);

    mShoot.setVolume(volume);
    mShoot.play();

    SoundBuffer bDrop, bFall;
    bDrop.loadFromFile("sound/stone_drop.ogg");
    bFall.loadFromFile("sound/stone_fall.ogg");

    Sound sdDrop, sdFall;
    sdDrop.setBuffer(bDrop);
    sdFall.setBuffer(bFall);

    int imax=21-player.diffucultyLevel;
    if(imax<15) imax=15;

    for(;i<imax&&score<10;i++)
    {
        sTarget.setPosition(engine()%400+1100,650+engine()%50);
        sArrow.setPosition(Vector2f(sPlayer.getPosition().x+50,sPlayer.getPosition().y+70));
        sStone.setPosition(Vector2f(sPlayer.getPosition().x+30,sPlayer.getPosition().y+50));
        while(!isFly)
        {
            if(isPause==false){
            Event event;
            while (window.pollEvent(event)&&isGuide_temp==false)
            {
                if (event.type == Event::Closed)
                {
                    window.close();
                    return;
                }
                if(Keyboard::isKeyPressed(Keyboard::Escape))
                {
                    window.close();
                    return;
                }
                if(Keyboard::isKeyPressed(Keyboard::Up)) sArrow.rotate(-3);
                else if(Keyboard::isKeyPressed(Keyboard::Down)) sArrow.rotate(3);
                if(Keyboard::isKeyPressed(Keyboard::P)) {isPause=true;while(Keyboard::isKeyPressed(Keyboard::P));mShoot.pause();}
                if(Mouse::isButtonPressed(Mouse::Left)) isFly=true;
                if(Keyboard::isKeyPressed(Keyboard::Tab)) isGuide_temp=true;
                if(Keyboard::isKeyPressed(Keyboard::LBracket)||(Keyboard::isKeyPressed(Keyboard::Dash))&&volume>0) volume--;
                if(Keyboard::isKeyPressed(Keyboard::RBracket)||(Keyboard::isKeyPressed(Keyboard::Add))&&volume<100) volume++;
                if(Keyboard::isKeyPressed(Keyboard::Num0)) volume=0;
            }
            if(!Keyboard::isKeyPressed(Keyboard::Tab)) isGuide_temp=false;
            sCursor.setPosition(Vector2f(Mouse::getPosition().x,Mouse::getPosition().y-50));
            txtAttempt.setString("Attempt: "+to_string(i)+"/"+to_string(imax));
            txtScore.setString("Score: "+to_string(score)+"/10");

            mShoot.setVolume(volume);

            window.clear();
            window.draw(sBackShoot);
            window.draw(sPlayer);
            window.draw(txtScore);
            window.draw(txtAttempt);
            window.draw(sTarget);
            window.draw(sArrow);
            }
            if(isPause==true)
            {
                window.clear();
                window.draw(sBackShoot);
                if(Keyboard::isKeyPressed(Keyboard::P)) {isPause=false;while(Keyboard::isKeyPressed(Keyboard::P));mShoot.play();}
                sCursor.setPosition(Vector2f(Mouse::getPosition().x,Mouse::getPosition().y-50));
                window.draw(txtPause);
            }
            if(isGuide_temp==true) window.draw(sGShoot);
            window.draw(sCursor);
            window.display();

        }
        sdDrop.play();
        stone_speed.x=40*cos(sArrow.getRotation()*1.0*pi/180);
        stone_speed.y=30*sin(sArrow.getRotation()*1.0*pi/180);
        sArrow.setPosition(-1000,-1000);
        sArrow.setRotation(0);
        while(!isCollide(sStone,sTarget)&&sStone.getPosition().y<950)
        {
            sStone.move(stone_speed);
            stone_speed.y+=1;

            window.clear();
            window.draw(sBackShoot);
            window.draw(sPlayer);
            window.draw(txtScore);
            window.draw(txtAttempt);
            window.draw(sTarget);
            window.draw(sStone);
            window.draw(sCursor);
            window.display();
        }
        sdFall.play();
        if(isCollide(sStone,sTarget)) score++;
        isFly=false;
    }
    Text txtEnd;
    txtEnd.setString(score==10?"You win!":"You lose!");
    txtEnd.setFont(aqum);
    txtEnd.setPosition(400,500);
    txtEnd.setCharacterSize(50);
    txtEnd.setFillColor(score==10?Color::Green:Color::Red);
    txtEnd.setOutlineColor(Color::Black);
    txtEnd.setOutlineThickness(3);

    window.clear();
    window.draw(sBackShoot);
    window.draw(sPlayer);
    window.draw(txtEnd);
    window.draw(sCursor);
    window.display();

    mShoot.pause();
    if(score==10) sdWin.play();
    else sdLose.play();
    Sleep(5000);
    player.coins+=(score==10?(20-i):0);

    mBackground.setVolume(volume);
    mBackground.play();
}

void Game::finalChallenge(RenderWindow &window)
{
    int monster_hp=50+10*player.diffucultyLevel;

    Texture tMonster;
    Texture tSword;
    tMonster.loadFromFile("textures/dragon.png");
    tMonster.setSmooth(true);
    tSword.loadFromFile("textures/wood_sword.png");
    tSword.setSmooth(true);

    Sprite sMonster;
    Sprite sSword;

    sMonster.setTexture(tMonster);
    sMonster.setScale(0.4,0.4);
    sMonster.setPosition(500+engine()%1000,300);

    Sprite sPlayer=player.sprite;
    sPlayer.setPosition(sPlayer.getPosition().x,790);
    sSword.setTexture(tSword);
    sSword.setScale(0.1,0.1);
    sSword.setPosition(Vector2f(sPlayer.getPosition().x+10,sPlayer.getPosition().y+10));

    Text txtMHp;
    txtMHp.setFont(aqum);
    txtMHp.setPosition(1200,300);
    txtMHp.setCharacterSize(50);
    txtMHp.setFillColor(Color::Blue);
    txtMHp.setOutlineColor(Color::Black);
    txtMHp.setOutlineThickness(3);

    Texture tBox;
    tBox.loadFromFile("textures/box.png");
    tBox.setSmooth(true);
    Sprite sBox;
    sBox.setTexture(tBox);
    sBox.setScale(0.1,0.1);
    sBox.setPosition(-500,-500);

    SoundBuffer bDamage, bSword1, bSword2;
    bDamage.loadFromFile("sound/damage.ogg");
    bSword1.loadFromFile("sound/sword_1.ogg");
    bSword2.loadFromFile("sound/sword_2.ogg");

    Sound sdDamage, sdSword1, sdSword2;
    sdDamage.setBuffer(bDamage);
    sdSword1.setBuffer(bSword1);
    sdSword2.setBuffer(bSword2);

    player.speed=0;

    int monster_speed=0;
    int score=0;
    int i=0;

    SoundBuffer bBox;
    bBox.loadFromFile("sound/box.ogg");
    Sound sdBox;
    sdBox.setBuffer(bBox);

    while(player.hp>0&&i<20&&(monster_hp>0||score<15))
    {
        if(isPause==false){
        if(sPlayer.getPosition().y<790) player.speed+=3;
        else player.speed = 0;

        if(sMonster.getPosition().y<700) monster_speed+=3;
        else monster_speed=(engine()%20==0)?(-10):0;

        int mx=(engine()%5==0)?(engine()%40-20):0;

        sMonster.move(mx,monster_speed);
        if(monster_hp<=0) {sMonster.setPosition(-2000,-2000);monster_hp=0;}

        float xDist=(-sPlayer.getPosition().x+sMonster.getPosition().x);
        if(xDist<-300) xDist=abs(sPlayer.getPosition().x-sMonster.getPosition().x-250);
        float dist=sqrt(xDist*xDist);
        if(sPlayer.getPosition().y<500) dist=1000;

        if(dist<100&&cd>20)
        {
            sdDamage.play();
            player.hp-=player.damage;
            cd=0;
        }

        if(sBox.getPosition().x<-300&&score<15) sBox.setPosition(engine()%1600+100,0);
        if(sBox.getPosition().x>sMonster.getPosition().x-100&&sBox.getPosition().x<sMonster.getPosition().x+500&&sBox.getPosition().y<100) sBox.setPosition(-500,-500);
        if(isCollide(sPlayer,sBox)&&score<15) {i++;score++;sdBox.play();sBox.setPosition(-500,-500);}
        else if(sBox.getPosition().y>900&&score<15) {i++;sdBox.play();sBox.setPosition(-500,-500);}
        if(sBox.getPosition().y>=0&&score<15) sBox.move(0,5);
        if(score>=15) sBox.setPosition(-500,-500);

        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
                return;
            }
            if(Keyboard::isKeyPressed(Keyboard::Escape))
            {
                window.close();
                return;
            }
            if(Keyboard::isKeyPressed(Keyboard::Right)||Keyboard::isKeyPressed(Keyboard::D)) sPlayer.move(5,0);
            if(Keyboard::isKeyPressed(Keyboard::Left)||Keyboard::isKeyPressed(Keyboard::A)) sPlayer.move(-5,0);
            if((Keyboard::isKeyPressed(Keyboard::Up)||Keyboard::isKeyPressed(Keyboard::W))&&sPlayer.getPosition().y>=790) player.jump();
            if(Keyboard::isKeyPressed(Keyboard::P)) {isPause=true;while(Keyboard::isKeyPressed(Keyboard::P));mFight.pause();}
            if(Mouse::isButtonPressed(Mouse::Left)&&(dist>=100)&&(dist<=150)&&cd>20)
            {
                if(engine()%2==0) sdSword1.play();
                else sdSword2.play();
                monster_hp-=player.attack;
                monster_speed=-30;
                cd=0;
            }
        }
        sPlayer.move(0,player.speed);

        txtCoins.setString("coins: "+to_string(player.coins));
        txtHp.setString("hp: "+to_string(player.hp));

        sSword.setPosition(Vector2f(sPlayer.getPosition().x+35,sPlayer.getPosition().y+70));
        sCursor.setPosition(Vector2f(Mouse::getPosition().x,Mouse::getPosition().y-50));
        txtHp.setString("HP: "+to_string(player.hp));
        txtMHp.setString("Monster HP: "+to_string(monster_hp));

        if(sPlayer.getPosition().x>1900) sPlayer.setPosition(1900,sPlayer.getPosition().y);
        if(sPlayer.getPosition().x<30) sPlayer.setPosition(30,sPlayer.getPosition().y);
        if(sMonster.getPosition().x>1800) sMonster.setPosition(1800,sMonster.getPosition().y);
        if(sMonster.getPosition().x<150) sMonster.setPosition(150,sMonster.getPosition().y);

        cd++;

        Text txtScore;
        txtScore.setString("Score: "+to_string(score)+"/15");
        txtScore.setFont(aqum);
        txtScore.setPosition(100,100);
        txtScore.setCharacterSize(24);
        txtScore.setFillColor(Color::White);
        txtScore.setOutlineColor(Color::Black);
        txtScore.setOutlineThickness(2);

        Text txtAttempt;
        txtAttempt.setString("Attempt: "+to_string(i)+"/20");
        txtAttempt.setFont(aqum);
        txtAttempt.setPosition(100,150);
        txtAttempt.setCharacterSize(24);
        txtAttempt.setFillColor(Color::White);
        txtAttempt.setOutlineColor(Color::Black);
        txtAttempt.setOutlineThickness(2);

        window.clear();
        window.draw(sBackground);
        window.draw(sPlayer);
        window.draw(sSword);
        window.draw(sMonster);
        window.draw(sUp);
        window.draw(txtHp);
        window.draw(txtCoins);
        window.draw(txtName);
        window.draw(sBox);
        window.draw(txtAttempt);
        window.draw(txtScore);
        window.draw(txtMHp);
        }
        if(isPause==true)
        {
            window.clear();
            window.draw(sBackground);
            if(Keyboard::isKeyPressed(Keyboard::P)) {isPause=false;while(Keyboard::isKeyPressed(Keyboard::P));mBackground.play();}
            sCursor.setPosition(Vector2f(Mouse::getPosition().x,Mouse::getPosition().y-50));
            window.draw(txtPause);
        }
        window.draw(sCursor);
        window.display();
    }
    if(monster_hp>0||score<15)
    {
        mBackground.stop();

        Text txtLose;
        txtLose.setString("GAME OVER");
        txtLose.setFont(aqum);
        txtLose.setPosition(600,600);
        txtLose.setCharacterSize(100);
        txtLose.setFillColor(Color::Red);

        if(monster_hp>0){
        player.coins=10;
        player.hp=10;
        player.attack=3;
        player.damage=3;
        player.diffucultyLevel=1;
        }
        save();

        window.clear();
        window.draw(txtLose);
        window.display();

        sdLose.play();
        Sleep(5000);
        window.close();
    }
    else
    {
        mBackground.stop();

        Text txtLose;
        txtLose.setString("You have completed the game!");
        txtLose.setFont(aqum);
        txtLose.setPosition(200,600);
        txtLose.setCharacterSize(80);
        txtLose.setFillColor(Color::Green);

        save();

        window.clear();
        window.draw(txtLose);
        window.display();

        sdWin.play();
        Sleep(5000);
        window.close();
    }
}

void Game::dropChallenge(RenderWindow &window)
{
    Event event;
    for(int i=0;i<100;i++)
    {
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
                return;
            }
            if(Keyboard::isKeyPressed(Keyboard::Escape))
            {
                window.close();
                return;
            }
        }
        sBackground.setColor(Color(255,255,255,100-i));
        mBackground.setVolume(volume-i*volume/100);
        window.clear();
        window.draw(sBackground);
        window.display();
    }
    sBackground.setColor(Color(255,255,255,255));

    mBackground.setVolume(volume);
    mBackground.pause();

    Texture tBox;
    Texture tGDrop;
    Texture tBackDrop;
    tBox.loadFromFile("textures/box.png");
    tBox.setSmooth(true);
    tGDrop.loadFromFile("textures/guide_drop.jpg");
    tGDrop.setSmooth(true);
    tBackDrop.loadFromFile("textures/back_drop.png");
    Sprite sBox;
    Sprite sGDrop;
    Sprite sBackDrop;
    sBox.setTexture(tBox);
    sBox.setScale(0.1,0.1);
    sGDrop.setTexture(tGDrop);
    sGDrop.setPosition(300,100);
    sBackDrop.setTexture(tBackDrop);
    sBackDrop.setScale(1,0.8);

    bool isGuide_temp=false;

    Sprite sPlayer=player.sprite;
    sPlayer.setPosition(sPlayer.getPosition().x,790);

    int score=0;
    int i=0;

    mDrop.setVolume(volume);
    mDrop.play();

    SoundBuffer bBox;
    bBox.loadFromFile("sound/box.ogg");
    Sound sdBox;
    sdBox.setBuffer(bBox);

    int imax=21-player.diffucultyLevel;
    if(imax<15) imax=15;

    for(;i<imax&&score<10;i++)
    {
        sBox.setPosition(engine()%1800,0);
        while((!isCollide(sBox,sPlayer))&&(sBox.getPosition().y<900))
        {
            if(isPause==false){
            if(isGuide_temp==false){
            sBox.move(0,3);
            player.speed=0;}
            Event event;
            while (window.pollEvent(event)&&isGuide_temp==false)
            {
                if (event.type == Event::Closed)
                {
                    window.close();
                    return;
                }
                if(Keyboard::isKeyPressed(Keyboard::Escape))
                {
                    window.close();
                    return;
                }
                if(Keyboard::isKeyPressed(Keyboard::Right)||Keyboard::isKeyPressed(Keyboard::D)) sPlayer.move(5,0);
                if(Keyboard::isKeyPressed(Keyboard::Left)||Keyboard::isKeyPressed(Keyboard::A)) sPlayer.move(-5,0);
                if(Keyboard::isKeyPressed(Keyboard::P)) {isPause=true;while(Keyboard::isKeyPressed(Keyboard::P));mDrop.pause();}
                if(Keyboard::isKeyPressed(Keyboard::LBracket)||(Keyboard::isKeyPressed(Keyboard::Dash))&&volume>0) volume--;
                if(Keyboard::isKeyPressed(Keyboard::RBracket)||(Keyboard::isKeyPressed(Keyboard::Add))&&volume<100) volume++;
                if(Keyboard::isKeyPressed(Keyboard::Num0)) volume=0;
                if(Keyboard::isKeyPressed(Keyboard::Tab)) {isGuide_temp=true;}
            }
            if(!Keyboard::isKeyPressed(Keyboard::Tab)) isGuide_temp=false;
            sCursor.setPosition(Vector2f(Mouse::getPosition().x,Mouse::getPosition().y-50));

            Text txtScore;
            txtScore.setString("Score: "+to_string(score)+"/10");
            txtScore.setFont(aqum);
            txtScore.setPosition(100,100);
            txtScore.setCharacterSize(24);
            txtScore.setFillColor(Color::White);
            txtScore.setOutlineColor(Color::Black);
            txtScore.setOutlineThickness(2);

            Text txtAttempt;
            txtAttempt.setString("Attempt: "+to_string(i)+"/"+to_string(imax));
            txtAttempt.setFont(aqum);
            txtAttempt.setPosition(100,150);
            txtAttempt.setCharacterSize(24);
            txtAttempt.setFillColor(Color::White);
            txtAttempt.setOutlineColor(Color::Black);
            txtAttempt.setOutlineThickness(2);

            mDrop.setVolume(volume);

            window.clear();
            window.draw(sBackDrop);
            window.draw(sPlayer);
            window.draw(sBox);
            window.draw(txtScore);
            window.draw(txtAttempt);
            if(isGuide_temp==true) window.draw(sGDrop);
            }
            if(isPause==true)
            {
                window.clear();
                window.draw(sBackDrop);
                sCursor.setPosition(Vector2f(Mouse::getPosition().x,Mouse::getPosition().y-50));
                if(Keyboard::isKeyPressed(Keyboard::P)) {isPause=false;while(Keyboard::isKeyPressed(Keyboard::P));mDrop.play();}
                window.draw(txtPause);
            }
            window.draw(sCursor);
            window.display();
        }
        sdBox.play();
        if(isCollide(sBox,sPlayer)) score++;
    }
    Text txtEnd;
    txtEnd.setString(score==10?"You win!":"You lose!");
    txtEnd.setFont(aqum);
    txtEnd.setPosition(400,500);
    txtEnd.setCharacterSize(50);
    txtEnd.setFillColor(score==10?Color::Green:Color::Red);
    txtEnd.setOutlineColor(Color::Black);
    txtEnd.setOutlineThickness(3);

    window.clear();
    window.draw(sBackDrop);
    window.draw(sPlayer);
    window.draw(txtEnd);
    window.draw(sCursor);
    window.display();

    mDrop.pause();
    if(score==10) sdWin.play();
    else sdLose.play();
    Sleep(5000);
    player.coins+=(score==10?(20-i):0);

    mBackground.setVolume(volume);
    mBackground.play();
}

void Game::openStore(RenderWindow &window)
{
    while(Keyboard::isKeyPressed(Keyboard::M));

    Texture tBack;
    tBack.loadFromFile("textures/back_store.jpg");
    tBack.setSmooth(true);

    Sprite sBack;
    sBack.setTexture(tBack);
    sBack.setScale(1720.0/1280.0,880.0/905.0);
    sBack.setPosition(100,100);

    Text txtBDamage;
    txtBDamage.setString("improve\ndamage\n10 coins\npress 1");
    txtBDamage.setCharacterSize(70);
    txtBDamage.setFont(aqum);
    txtBDamage.setFillColor(Color::White);

    Text txtBArmor;
    txtBArmor.setString("improve\narmor\n15 coins\npress 2");
    txtBArmor.setCharacterSize(70);
    txtBArmor.setFont(aqum);
    txtBArmor.setFillColor(Color::White);

    Text txtBHeal;
    txtBHeal.setString("heal\n7 coins\npress 3");
    txtBHeal.setCharacterSize(70);
    txtBHeal.setFont(aqum);
    txtBHeal.setFillColor(Color::White);
    txtBHeal.setPosition(1200,300);

    Text txtNotEnough;
    txtNotEnough.setString("not enough coins!");
    txtNotEnough.setCharacterSize(100);
    txtNotEnough.setFont(aqum);
    txtNotEnough.setFillColor(Color::Red);
    txtNotEnough.setPosition(-1000,-1000);

    bool isOpened=true;
    while(isOpened)
    {
        cd++;
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
                isOpened=false;
            }
            if(Keyboard::isKeyPressed(Keyboard::Escape))
            {
                window.close();
                isOpened=false;
            }
            if(Keyboard::isKeyPressed(Keyboard::M)) isOpened=false;
            if(Keyboard::isKeyPressed(Keyboard::Num1)&&player.attack<10&&player.coins>=10)
            {
                if(player.attack==3) {player.attack=5;player.coins-=10;}
                else if(player.attack==5) {player.attack=10;player.coins-=10;}
                while(Keyboard::isKeyPressed(Keyboard::Num1));
            }
            else if(Keyboard::isKeyPressed(Keyboard::Num1)&&player.attack<10&&player.coins<10)
            {
                txtNotEnough.setPosition(500,200);
                cd=0;
            }
            if(Keyboard::isKeyPressed(Keyboard::Num2)&&player.damage==3&&player.coins>=15)
            {
                player.damage=1;
                player.coins-=15;
                while(Keyboard::isKeyPressed(Keyboard::Num2));
            }
            else if(Keyboard::isKeyPressed(Keyboard::Num2)&&player.damage==3&&player.coins<15)
            {
                txtNotEnough.setPosition(500,200);
                cd=0;
            }
            if(Keyboard::isKeyPressed(Keyboard::Num3)&&player.hp<10&&player.coins>=7)
            {
                player.hp=10;
                player.coins-=7;
                while(Keyboard::isKeyPressed(Keyboard::Num3));
            }
            else if(Keyboard::isKeyPressed(Keyboard::Num3)&&player.hp<10&&player.coins<7)
            {
                txtNotEnough.setPosition(500,200);
                cd=0;
            }
        }
        if(player.attack<10) txtBDamage.setPosition(200,300);
        else txtBDamage.setPosition(-1000,-1000);
        if(player.damage==3) txtBArmor.setPosition(700,300);
        else txtBArmor.setPosition(-1000,-1000);

        if(cd>=100)
        {
            cd=0;
            txtNotEnough.setPosition(-1000,-1000);
        }

        sCursor.setPosition(Vector2f(Mouse::getPosition().x,Mouse::getPosition().y-50));

        txtCoins.setString("Coins: "+to_string(player.coins));
        txtHp.setString("hp: "+to_string(player.hp));

        window.clear();
        window.draw(sBackground);
        window.draw(sBack);
        window.draw(sUp);
        window.draw(txtCoins);
        window.draw(txtHp);
        window.draw(txtBArmor);
        window.draw(txtBDamage);
        window.draw(txtBHeal);
        window.draw(txtNotEnough);
        window.draw(sCursor);
        window.display();
    }
}

void Game::casino(RenderWindow &window)
{
    Event event;
    for(int i=0;i<100;i++)
    {
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
                return;
            }
            if(Keyboard::isKeyPressed(Keyboard::Escape))
            {
                window.close();
                return;
            }
        }
        sBackground.setColor(Color(255,255,255,100-i));
        mBackground.setVolume(volume-i*volume/100);
        window.clear();
        window.draw(sBackground);
        window.display();
    }
    sBackground.setColor(Color(255,255,255,255));
    mBackground.setVolume(volume);
    mBackground.pause();

    Music mBackCasino;
    mBackCasino.openFromFile("music/casino.ogg");
    mBackCasino.setLoop(true);
    mBackCasino.setVolume(volume);
    mBackCasino.play();

    Texture tBack, tWheel, tArrow;
    tBack.loadFromFile("textures/back_casino.jpg");
    tWheel.loadFromFile("textures/casino_wheel.png");
    tWheel.setSmooth(true);
    tArrow.loadFromFile("textures/arrow.png");
    tArrow.setSmooth(true);

    Sprite sBackCasino, sWheel, sArrow;
    sBackCasino.setTexture(tBack);
    sWheel.setTexture(tWheel);
    sWheel.setOrigin(256,256);
    sWheel.setPosition(960,540);
    sArrow.setTexture(tArrow);
    sArrow.setScale(0.02,0.02);
    sArrow.setRotation(90);
    sArrow.setPosition(1000,200);

    Text txtCasino;
    txtCasino.setFont(aqum);
    txtCasino.setCharacterSize(100);
    txtCasino.setColor(Color::White);
    txtCasino.setString("press q to quit\npress c to choose color\npress n to choose number");
    txtCasino.setPosition(200,400);

    bool isPlay=true;
    char state='c';
    char gameType='0';
    int bet=0;
    int sectNumber=-1;
    char sectColor='0';

    while(isPlay)
    {
        gameType='0';
        while(state=='c'&&isPlay==true)
        {
            Event event;
            while (window.pollEvent(event))
            {
                if (event.type == Event::Closed)
                {
                    window.close();
                    isPlay=false;
                    return;
                }
                if(Keyboard::isKeyPressed(Keyboard::Escape))
                {
                    window.close();
                    isPlay=false;
                    return;
                }
                if(Keyboard::isKeyPressed(Keyboard::Q))
                {
                    isPlay=false;
                    gameType='0';
                    mBackground.play();
                    return;
                }
                if(Keyboard::isKeyPressed(Keyboard::C))
                {
                    gameType='c';
                    state='b';
                }
                if(Keyboard::isKeyPressed(Keyboard::N))
                {
                    gameType='n';
                    state='b';
                }
            }

            window.clear();
            window.draw(sBackCasino);
            window.draw(txtCasino);
            window.display();
        }
        while(state=='b'&&isPlay==true)
        {
            txtCasino.setString("press 1/2/3 to place\na bet of 1/5/10 coins");
            Event event;
            while (window.pollEvent(event))
            {
                if (event.type == Event::Closed)
                {
                    window.close();
                    isPlay=false;
                    return;
                }
                if(Keyboard::isKeyPressed(Keyboard::Escape))
                {
                    window.close();
                    isPlay=false;
                    return;
                }
                if(Keyboard::isKeyPressed(Keyboard::Num1)&&player.coins>=1)
                {
                    bet=1;
                    state='c';
                }
                if(Keyboard::isKeyPressed(Keyboard::Num2)&&player.coins>=5)
                {
                    bet=5;
                    state='c';
                }
                if(Keyboard::isKeyPressed(Keyboard::Num3)&&player.coins>=10)
                {
                    bet=10;
                    state='c';
                }
            }

            window.clear();
            window.draw(sBackCasino);
            window.draw(txtCasino);
            window.display();
        }
        player.coins-=bet;
        int number=18;
        while(state=='c'&&isPlay==true&&gameType=='n')
        {
            txtCasino.setString("Choose number.\nUse up and down arrows.\nPress space to apply.");

            Text txtNumber;
            txtNumber.setFont(aqum);
            txtNumber.setCharacterSize(100);
            txtNumber.setColor(Color::White);
            txtNumber.setPosition(200,100);

            Event event;
            while (window.pollEvent(event))
            {
                if (event.type == Event::Closed)
                {
                    window.close();
                    isPlay=false;
                    return;
                }
                if(Keyboard::isKeyPressed(Keyboard::Escape))
                {
                    window.close();
                    isPlay=false;
                    return;
                }
                if(Keyboard::isKeyPressed(Keyboard::Up)&&number<36)
                {
                    number++;
                    while(Keyboard::isKeyPressed(Keyboard::Up));
                }
                if(Keyboard::isKeyPressed(Keyboard::Down)&&number>0)
                {
                    number--;
                    while(Keyboard::isKeyPressed(Keyboard::Down));
                }
                if(Keyboard::isKeyPressed(Keyboard::Space))
                {
                    state='p';
                }
            }
            txtNumber.setString(to_string(number));
            window.clear();
            window.draw(sBackCasino);
            window.draw(txtCasino);
            window.draw(txtNumber);
            window.display();
        }
        while(state=='c'&&isPlay==true&&gameType=='c')
        {
            txtCasino.setString("Choose color.\nPress R/B to choose\nred or black.");

            Event event;
            while (window.pollEvent(event))
            {
                if (event.type == Event::Closed)
                {
                    window.close();
                    isPlay=false;
                    return;
                }
                if(Keyboard::isKeyPressed(Keyboard::Escape))
                {
                    window.close();
                    isPlay=false;
                    return;
                }
                if(Keyboard::isKeyPressed(Keyboard::R))
                {
                    sectColor='r';
                    state='p';
                }
                else if(Keyboard::isKeyPressed(Keyboard::B))
                {
                    sectColor='b';
                    state='p';
                }
            }
            window.clear();
            window.draw(sBackCasino);
            window.draw(txtCasino);
            window.display();
        }

        window.clear();
        window.draw(sBackCasino);
        window.draw(sWheel);
        window.draw(sArrow);
        window.display();
        Sleep(500);

        float angleSpeed=500+engine()%700;

        while(state=='p'&&isPlay==true)
        {
            Event event;
            while (window.pollEvent(event))
            {
                if (event.type == Event::Closed)
                {
                    window.close();
                    isPlay=false;
                    return;
                }
                if(Keyboard::isKeyPressed(Keyboard::Escape))
                {
                    window.close();
                    isPlay=false;
                    return;
                }
            }
            sWheel.rotate(angleSpeed);
            angleSpeed*=0.98;

            if(angleSpeed<=3) state='s';

            window.clear();
            window.draw(sBackCasino);
            window.draw(sWheel);
            window.draw(sArrow);
            window.display();
        }
        Sleep(3000);
        bool win=false;
        while(state=='s'&&isPlay==true)
        {
            Event event;
            while (window.pollEvent(event))
            {
                if (event.type == Event::Closed)
                {
                    window.close();
                    isPlay=false;
                    return;
                }
                if(Keyboard::isKeyPressed(Keyboard::Escape))
                {
                    window.close();
                    isPlay=false;
                    return;
                }
            }
            int sector;
            char color;
            float rotation=360-sWheel.getRotation();
            int sectors[37]={0,32,15,19,4,21,2,25,17,34,6,27,13,36,11,30,8,23,10,5,24,16,33,1,20,14,31,9,22,18,29,7,28,12,35,3,26};
            sector=sectors[int(rotation*37/360)];
            int i=int(rotation*37/360);
            if(i%2==1&&i!=0) color='r';
            else if(i!=0) color='b';
            else color='0';
            if(gameType=='c'&&sectColor==color) win=true;
            if(gameType=='n'&&sectNumber==sector) win=true;
            state='e';
        }
        while(state=='e')
        {
            if(win==true) txtCasino.setString("You win!");
            else txtCasino.setString("You lose!");
            if(win==true&&gameType=='c') player.coins+=2*bet;
            if(win==true&&gameType=='n') player.coins+=11*bet;
            window.clear();
            window.draw(sBackCasino);
            window.draw(txtCasino);
            window.display();
            Sleep(5000);
            state='0';
        }
        isPlay=false;
    }
    save();
    mBackCasino.stop();
    mBackground.play();
}

void Game::say(RenderWindow &window, string strPlayer, string strSoldier, string strContinue, int backCastle)
{
    Texture tBackCastle, tSoldier;
    if(backCastle==1) tBackCastle.loadFromFile("textures/back_castle.jpg");
    else tBackCastle.loadFromFile("textures/back_castle2.jpg");
    tSoldier.loadFromFile("textures/soldier.png");

    Sprite sBackCastle, sSoldier;
    sBackCastle.setTexture(tBackCastle);
    sSoldier.setTexture(tSoldier);
    sSoldier.setScale(0.3,0.3);
    sSoldier.setPosition(1250,700);
    if(backCastle==2) sSoldier.setPosition(-1000,0);

    player.sprite.setPosition(300,800);
    if(backCastle==2) player.sprite.setPosition(685,player.sprite.getPosition().y);

    Text txtPlayer, txtSoldier, txtContinue;

    txtPlayer.setFont(aqum);
    txtPlayer.setCharacterSize(30);
    txtPlayer.setColor(Color::White);
    txtPlayer.setOutlineColor(Color::Black);
    txtPlayer.setOutlineThickness(2);
    txtPlayer.setPosition(50,600);
    if(backCastle==2) txtPlayer.setPosition(400,1000);
    txtPlayer.setString(strPlayer);

    txtSoldier.setFont(aqum);
    txtSoldier.setCharacterSize(30);
    txtSoldier.setColor(Color::White);
    txtSoldier.setOutlineColor(Color::Black);
    txtSoldier.setOutlineThickness(2);
    txtSoldier.setPosition(1200,600);
    if(backCastle==2) txtSoldier.setPosition(500,400);
    txtSoldier.setString(strSoldier);

    txtContinue.setFont(aqum);
    txtContinue.setCharacterSize(40);
    txtContinue.setColor(Color::White);
    txtContinue.setOutlineColor(Color::Black);
    txtContinue.setOutlineThickness(2);
    txtContinue.setPosition(450,100);
    if(backCastle==2) txtContinue.setPosition(450,0);
    txtContinue.setString(strContinue);

    bool isContinue=false;

    while(isContinue==false)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
                return;
            }
            if(Keyboard::isKeyPressed(Keyboard::Escape))
            {
                window.close();
                return;
            }
            if(Keyboard::isKeyPressed(Keyboard::Space))
            {
                isContinue=true;
                while(Keyboard::isKeyPressed(Keyboard::Space));
            }
        }

        window.clear();
        window.draw(sBackCastle);
        window.draw(player.sprite);
        window.draw(sSoldier);
        window.draw(txtPlayer);
        window.draw(txtSoldier);
        window.draw(txtContinue);
        window.display();
    }
}

void Game::castle(RenderWindow &window)
{
    Event event;
    for(int i=0;i<100;i++)
    {
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
                return;
            }
            if(Keyboard::isKeyPressed(Keyboard::Escape))
            {
                window.close();
                return;
            }
        }
        sBackground.setColor(Color(255,255,255,100-i));
        window.clear();
        window.draw(sBackground);
        window.display();
    }
    sBackground.setColor(Color(255,255,255,255));

    Texture tBackCastle, tSoldier;
    tBackCastle.loadFromFile("textures/back_castle.jpg");
    tSoldier.loadFromFile("textures/soldier.png");

    Sprite sBackCastle, sSoldier;
    sBackCastle.setTexture(tBackCastle);
    sSoldier.setTexture(tSoldier);
    sSoldier.setScale(0.3,0.3);
    sSoldier.setPosition(1250,700);

    player.sprite.setPosition(300,800);

    Text txtPlayer, txtSoldier, txtContinue;

    txtPlayer.setFont(aqum);
    txtPlayer.setCharacterSize(30);
    txtPlayer.setColor(Color::White);
    txtPlayer.setOutlineColor(Color::Black);
    txtPlayer.setOutlineThickness(2);
    txtPlayer.setPosition(50,600);

    txtSoldier.setFont(aqum);
    txtSoldier.setCharacterSize(30);
    txtSoldier.setColor(Color::White);
    txtSoldier.setOutlineColor(Color::Black);
    txtSoldier.setOutlineThickness(2);
    txtSoldier.setPosition(1200,600);

    txtContinue.setFont(aqum);
    txtContinue.setCharacterSize(40);
    txtContinue.setColor(Color::White);
    txtContinue.setOutlineColor(Color::Black);
    txtContinue.setOutlineThickness(2);
    txtContinue.setPosition(450,100);
    txtContinue.setString("press space to continue\npress escape to exit castle");

    bool isContinue;

    string strSoldier="", strPlayer="", strContinue="press space to continue\npress escape to exit castle";
    strSoldier="so, you want to see a king?";
    say(window,strPlayer,strSoldier,strContinue,1);
    strSoldier="";
    strPlayer="yes. i need a permission to leave this town";
    say(window,strPlayer,strSoldier,strContinue,1);
    strSoldier= "i can't let you go";
    strPlayer="";
    say(window,strPlayer,strSoldier,strContinue,1);
    strSoldier= "";
    strPlayer="hmm.... what should i do?";
    say(window,strPlayer,strSoldier,strContinue,1);

    isContinue=false;
    while(isContinue==false)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
                return;
            }
            if(Keyboard::isKeyPressed(Keyboard::Escape))
            {
                window.close();
                return;
            }
            if(Keyboard::isKeyPressed(Keyboard::B)&&player.coins>=player.diffucultyLevel*40)
            {
                isContinue=true;
                player.coins-=player.diffucultyLevel*40;
                while(Keyboard::isKeyPressed(Keyboard::B));
            }
        }
        string cont="press escape to exit castle\npress b to bribe ("+to_string(player.diffucultyLevel*40)+" coins)";
        txtContinue.setString(cont);
        txtSoldier.setString("");
        txtPlayer.setString("i have something for you..");

        window.clear();
        window.draw(sBackCastle);
        window.draw(player.sprite);
        window.draw(sSoldier);
        window.draw(txtPlayer);
        window.draw(txtSoldier);
        window.draw(txtContinue);
        window.display();
    }
    for(int i=0;i<100;i++)
    {
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
                return;
            }
            if(Keyboard::isKeyPressed(Keyboard::Escape))
            {
                window.close();
                return;
            }
        }
        sBackCastle.setColor(Color(255,255,255,100-i));
        window.clear();
        window.draw(sBackCastle);
        window.display();
    }
    sBackCastle.setColor(Color(255,255,255,255));
    player.diffucultyLevel++;
    save();

    isContinue=false;

    strSoldier="what are you doing here?\nwhat do you want?";
    strPlayer="";
    strContinue="press space to continue\npress escape to exit castle";
    say(window,strPlayer,strSoldier,strContinue,2);
    strSoldier="";
    strPlayer="i want to leave this city and go home";
    say(window,strPlayer,strSoldier,strContinue,2);
    strSoldier="to leave this city, you must help me\ni will let you go home after you will complete my challenge";
    strPlayer="";
    say(window,strPlayer,strSoldier,strContinue,2);

    for(int i=0;i<100;i++)
    {
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
                return;
            }
            if(Keyboard::isKeyPressed(Keyboard::Escape))
            {
                window.close();
                return;
            }
        }
        sBackCastle.setColor(Color(255,255,255,100-i));
        window.clear();
        window.draw(sBackCastle);
        window.display();
    }
    sBackCastle.setColor(Color(255,255,255,255));
    mBackground.setVolume(volume);
    player.sprite.setPosition(50,790);
    finalChallenge(window);
}

void Game::update(RenderWindow &window)
{
    cd++;
    start_cd++;
    if(start_cd>1000) start_cd=1000;
    Sprite sPlayer=player.sprite;
    if(player.sprite.getPosition().y<790) player.speed+=3;
    else player.speed = 0;
    if(isPause==false){
    Event event;
    while (window.pollEvent(event))
    {
        if (event.type == Event::Closed)
        {
            window.close();
        }
        if(Keyboard::isKeyPressed(Keyboard::Escape))
        {
            window.close();
        }
        if(Keyboard::isKeyPressed(Keyboard::Right)||Keyboard::isKeyPressed(Keyboard::D)) player.sprite.move(5,0);
        if(Keyboard::isKeyPressed(Keyboard::Left)||Keyboard::isKeyPressed(Keyboard::A)) player.sprite.move(-5,0);
        if((Keyboard::isKeyPressed(Keyboard::Up)||Keyboard::isKeyPressed(Keyboard::W))&&player.sprite.getPosition().y>=790) player.jump();
        if(Keyboard::isKeyPressed(Keyboard::M)) openStore(window);
        if(Keyboard::isKeyPressed(Keyboard::F9))
        {
            cd=0;
            save();
        }
        if(Keyboard::isKeyPressed(Keyboard::LBracket)||(Keyboard::isKeyPressed(Keyboard::Dash))&&volume>0) volume--;
        if(Keyboard::isKeyPressed(Keyboard::RBracket)||(Keyboard::isKeyPressed(Keyboard::Add))&&volume<100) volume++;
        if(Keyboard::isKeyPressed(Keyboard::Num0)) volume=0;
        if(Keyboard::isKeyPressed(Keyboard::P)) {isPause=true;while(Keyboard::isKeyPressed(Keyboard::P));mBackground.pause();}
        if(Keyboard::isKeyPressed(Keyboard::Tab)) isGuide=true;
        else isGuide=false;
    }
    mBackground.setVolume(volume);
    sBackground.setColor(Color(255,255,255,255));
    player.sprite.move(0,player.speed);
    if(player.sprite.getPosition().x<0) player.sprite.setPosition(0,player.sprite.getPosition().y);
    if(player.sprite.getPosition().x>1800) player.sprite.setPosition(1800,player.sprite.getPosition().y);
    sCursor.setPosition(Vector2f(Mouse::getPosition().x,Mouse::getPosition().y-50));

    if(isCollide(player.sprite,sButtonDrop)&&player.sprite.getPosition().y<600) isDrop=true;
    if(isCollide(player.sprite,sButtonShoot)&&player.sprite.getPosition().y<600) isShoot=true;
    if(isCollide(player.sprite,sButtonCasino)&&player.sprite.getPosition().y<600) isCasino=true;
    if(player.sprite.getPosition().x>850&&player.sprite.getPosition().x<1000&&player.sprite.getPosition().y<550) isCastle=true;

    txtCoins.setString("Coins: "+to_string(player.coins));
    txtHp.setString("HP: "+to_string(player.hp));

    window.clear();
    window.draw(sBackground);
    window.draw(sButtonDrop);
    window.draw(sButtonShoot);
    window.draw(sButtonCasino);
    window.draw(player.sprite);

    if(isDrop)
    {
        dropChallenge(window);
        isDrop=false;
        player.sprite.setPosition(sPlayer.getPosition().x,790);
    }
    if(isShoot)
    {
        shootChallenge(window);
        isShoot=false;
        player.sprite.setPosition(sPlayer.getPosition().x,790);
    }
    if(isCasino)
    {
        casino(window);
        isCasino=false;
        player.sprite.setPosition(sPlayer.getPosition().x,790);
    }
    if(isCastle)
    {
        castle(window);
        isCastle=false;
        player.sprite.setPosition(sPlayer.getPosition().x,790);
    }

    if(engine()%3000==1)
    {
        fightChallenge(window);
        if(player.hp<=0) window.close();
        cd=80;
    }
    window.draw(sUp);
    window.draw(txtCoins);
    window.draw(txtHp);
    window.draw(txtName);
    if(start_cd<200&&player.diffucultyLevel==1&&player.coins==0&&player.hp==10&&player.attack==3&&player.damage==3) window.draw(txtStart);
    if(isGuide==true) window.draw(sGuide);
    if(cd<80&&cd>0) window.draw(txtSave);
    }
    if(isPause==true)
    {
        window.clear();
        window.draw(sBackground);
        window.draw(txtPause);
        sCursor.setPosition(Vector2f(Mouse::getPosition().x,Mouse::getPosition().y-50));
        if(Keyboard::isKeyPressed(Keyboard::P)) {isPause=false;while(Keyboard::isKeyPressed(Keyboard::P));mBackground.play();}
    }
    window.draw(sCursor);
    window.display();
}

void Game::choosePlayer(RenderWindow &window)
{
    ifstream fin("save/names.mmgsave");
    vector<string>names;
    while(!fin.eof())
    {
        string temp;
        fin>>temp;
        names.push_back(temp);
    }
    fin.close();

    int iter=0;
    string tempName="";
    bool checkName=true;

    Text txtTempName, txtNew;

    txtTempName.setFont(aqum);
    txtTempName.setCharacterSize(100);
    txtTempName.setPosition(500,400);
    txtTempName.setColor(Color::Black);

    txtNew.setFont(aqum);
    txtNew.setCharacterSize(40);
    txtNew.setPosition(500,800);
    txtNew.setColor(Color::Black);
    txtNew.setString("Press tab to create new player\npress up and down arrows to choose player\npress delete to delete player\npress enter to apply");

    Texture tBackMenu;
    tBackMenu.loadFromFile("textures/back_store.jpg");
    Sprite sBackMenu;
    sBackMenu.setTexture(tBackMenu);
    sBackMenu.setScale(1920/1280.0,1080/905.0);

    bool exit=false;
    while(!exit)
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
                return;
            }
            if(Keyboard::isKeyPressed(Keyboard::Escape))
            {
                window.close();
                return;
            }
            if(Keyboard::isKeyPressed(Keyboard::Delete)&&names.size()>1)
            {
                vector<string>temp;
                for(string st:names) if(st!=names[iter]) temp.push_back(st);
                names=temp;
                while(Keyboard::isKeyPressed(Keyboard::Delete));
                if(iter>0) iter--;
                else iter++;
            }
            if(Keyboard::isKeyPressed(Keyboard::Up)&&iter<names.size()-1&&iter!=-1)
            {
                iter++;
                while(Keyboard::isKeyPressed(Keyboard::Up));
            }
            if(Keyboard::isKeyPressed(Keyboard::Down)&&iter>0)
            {
                iter--;
                while(Keyboard::isKeyPressed(Keyboard::Down));
            }
            if(Keyboard::isKeyPressed(Keyboard::Return)&&checkName&&(!tempName.empty()))
            {
                exit=true;
                while(Keyboard::isKeyPressed(Keyboard::Return));
            }
            if(Keyboard::isKeyPressed(Keyboard::Tab)&&iter!=-1)
            {
                iter=-1;
                txtNew.setString("input new player's name\npress enter to apply");
                while(Keyboard::isKeyPressed(Keyboard::Tab));
                tempName="";
            }
            else if(iter==-1&&event.type == sf::Event::TextEntered)
            {
                Uint32 code=event.text.unicode;
                if(code>=33&&code<=125)
                {
                    tempName+=code;
                }
                checkName=true;
                for(string s:names) if(s==tempName) checkName=false;
            }
            if(iter==-1&&Keyboard::isKeyPressed(Keyboard::BackSpace))
            {
                if(!tempName.empty()) tempName.pop_back();
                while(Keyboard::isKeyPressed(Keyboard::BackSpace));
            }
        }
        if(iter!=-1) tempName=names[iter];
        txtTempName.setString(tempName);

        window.clear();
        window.draw(sBackMenu);
        window.draw(txtTempName);
        window.draw(txtNew);
        window.display();
    }
    playerName=tempName;
    if(iter==-1) names.push_back(tempName);
    ofstream fout("save/names.mmgsave");
    for(int i=0;i<names.size()-1;i++) if(names[i]!="") fout<<names[i]<<"\n";
    fout<<names[names.size()-1];
    fout.close();
}

void Game::menu(RenderWindow &window)
{
    Texture tBackMenu;
    tBackMenu.loadFromFile("textures/back_store.jpg");
    Sprite sBackMenu;
    sBackMenu.setTexture(tBackMenu);
    sBackMenu.setScale(1920/1280.0,1080/905.0);

    Texture tCredits;
    tCredits.loadFromFile("textures/credits.jpg");
    Sprite sCredits;
    sCredits.setTexture(tCredits);
    sCredits.setPosition(320,180);

    Texture tButtonPlay, tButtonCredits, tButtonExit;
    tButtonCredits.loadFromFile("textures/button_credits.png");
    tButtonCredits.setSmooth(true);
    tButtonPlay.loadFromFile("textures/button_play.png");
    tButtonPlay.setSmooth(true);
    tButtonExit.loadFromFile("textures/button_exit.png");
    tButtonExit.setSmooth(true);

    Sprite sButtonPlay, sButtonCredits, sButtonExit;
    sButtonCredits.setTexture(tButtonCredits);
    sButtonCredits.setScale(1.5,1.5);
    sButtonCredits.setPosition(1060,500);
    sButtonCredits.setOrigin(188,55);
    sButtonPlay.setTexture(tButtonPlay);
    sButtonPlay.setScale(1.5,1.5);
    sButtonPlay.setPosition(1060,200);
    sButtonPlay.setOrigin(188,55);
    sButtonExit.setTexture(tButtonExit);
    sButtonExit.setScale(1.5,1.5);
    sButtonExit.setPosition(1060,800);
    sButtonExit.setOrigin(188,55);

    char state='0';
    while((state=='0'||state=='c')&&window.isOpen())
    {
        sCursor.setPosition(Vector2f(Mouse::getPosition().x,Mouse::getPosition().y-50));
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
                state='1';
            }
            if(Keyboard::isKeyPressed(Keyboard::Escape))
            {
                window.close();
                state='1';
            }
            if(event.type==Event::MouseButtonPressed&&Mouse::isButtonPressed(Mouse::Left)&&state!='c')
            {
                if(isCollide(sCursor,sButtonCredits)) state='c';
                else if(isCollide(sCursor,sButtonExit)) state='e';
                else if(isCollide(sCursor,sButtonPlay)) state='p';
                while(Mouse::isButtonPressed(Mouse::Left));
            }
            if(event.type==Event::MouseButtonPressed&&Mouse::isButtonPressed(Mouse::Left)&&state=='c')
            {
                if(isCollide(sCursor,sCredits)) state='0';
                while(Mouse::isButtonPressed(Mouse::Left));
            }
        }
        if(isCollide(sCursor,sButtonCredits)) sButtonCredits.setScale(1.8,1.8);
        else sButtonCredits.setScale(1.5,1.5);
        if(isCollide(sCursor,sButtonExit)) sButtonExit.setScale(1.8,1.8);
        else sButtonExit.setScale(1.5,1.5);
        if(isCollide(sCursor,sButtonPlay)) sButtonPlay.setScale(1.8,1.8);
        else sButtonPlay.setScale(1.5,1.5);
        window.clear();
        window.draw(sBackMenu);
        if(state!='c'){
        window.draw(sButtonCredits);
        window.draw(sButtonExit);
        window.draw(sButtonPlay);
        }
        else if(state=='c') window.draw(sCredits);
        window.draw(sCursor);
        window.display();
    }
    if(state=='e'||state=='1') {window.close();return;}
}

void Game::start(RenderWindow &window)
{
    if(!window.isOpen()||player.coins!=0||player.hp!=10||player.attack!=3||player.damage!=3) return;
    Texture tBackStart, tShip, tPirateShip, tCannonball, tRaft;
    tBackStart.loadFromFile("textures/back_start.jpg");
    tShip.loadFromFile("textures/ship.png");
    tPirateShip.loadFromFile("textures/pirate_ship.png");
    tCannonball.loadFromFile("textures/cannonball.png");
    tRaft.loadFromFile("textures/raft.png");
    tBackStart.setSmooth(true);
    tShip.setSmooth(true);
    tPirateShip.setSmooth(true);
    tCannonball.setSmooth(true);
    tRaft.setSmooth(true);

    Sprite sBackStart, sShip, sPirateShip, sCannonball, sRaft;
    sBackStart.setTexture(tBackStart);

    sRaft.setTexture(tRaft);
    sRaft.setPosition(300,800);
    sRaft.setScale(0.3,0.3);

    sCannonball.setTexture(tCannonball);
    sCannonball.setScale(0.1,0.1);

    sShip.setTexture(tShip);
    sShip.setScale(0.3,0.3);
    sShip.setPosition(150,500);

    sPirateShip.setTexture(tPirateShip);
    sPirateShip.setScale(0.6,0.6);
    sPirateShip.setPosition(2500,400);

    SoundBuffer buffer;
    buffer.loadFromFile("sound/cannon.ogg");
    Sound sdCannon;
    sdCannon.setBuffer(buffer);

    bool isStop=false;
    Event event;

    for(int i=0;i<100&&isStop==false;i++)
    {
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
                isStop=true;
                start_cd=1000;
            }
            if(Keyboard::isKeyPressed(Keyboard::Escape))
            {
                window.close();
                isStop=true;
                start_cd=1000;
            }
            if(Keyboard::isKeyPressed(Keyboard::Space))
            {
                isStop=true;
                start_cd=1000;
            }
        }
        sShip.move(1,0);
        Sleep(10);
        window.clear();
        window.draw(sBackStart);
        window.draw(sShip);
        window.display();
    }
    Sleep(300);
    for(int i=0;i<500&&isStop==false;i++)
    {
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
                isStop=true;
                start_cd=1000;
            }
            if(Keyboard::isKeyPressed(Keyboard::Escape))
            {
                window.close();
                isStop=true;
                start_cd=1000;
            }
            if(Keyboard::isKeyPressed(Keyboard::Space))
            {
                isStop=true;
                start_cd=1000;
            }
        }
        sPirateShip.move(-3,0);
        Sleep(10);
        window.clear();
        window.draw(sBackStart);
        window.draw(sShip);
        window.draw(sPirateShip);
        window.display();
    }
    if(isStop==false) {sdCannon.play();
    Sleep(400);}
    sCannonball.setPosition(sPirateShip.getPosition().x-50,sPirateShip.getPosition().y-50);
    int cbSpeed=-30;
    for(int i=0;i<40&&isStop==false;i++)
    {
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
                isStop=true;
                start_cd=1000;
            }
            if(Keyboard::isKeyPressed(Keyboard::Escape))
            {
                window.close();
                isStop=true;
                start_cd=1000;
            }
            if(Keyboard::isKeyPressed(Keyboard::Space))
            {
                isStop=true;
                start_cd=1000;
            }
        }
        Sleep(10);
        sCannonball.move(-10,cbSpeed);
        cbSpeed+=3;
        window.clear();
        window.draw(sBackStart);
        window.draw(sShip);
        window.draw(sPirateShip);
        window.draw(sCannonball);
        window.display();
    }
    window.clear();
    window.display();
    if(isStop==false)Sleep(300);
    player.sprite.setPosition(sRaft.getPosition());
    double scale=0.3;
    for(int i=0;i<300&&isStop==false;i++)
    {
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
                isStop=true;
                start_cd=1000;
            }
            if(Keyboard::isKeyPressed(Keyboard::Escape))
            {
                window.close();
                isStop=true;
                start_cd=1000;
            }
            if(Keyboard::isKeyPressed(Keyboard::Space))
            {
                isStop=true;
                start_cd=1000;
            }
        }
        window.clear();
        window.draw(sBackStart);
        window.draw(sRaft);
        window.draw(player.sprite);
        window.display();

        sRaft.move(4,-1.2);
        sRaft.setScale(scale,2*scale);
        player.sprite.setScale(scale,scale);
        player.sprite.setPosition(sRaft.getPosition());
        scale*=0.995;

        Sleep(30);
    }
    for(int i=0;i<100&&isStop==false;i++)
    {
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
                isStop=true;
                start_cd=1000;
            }
            if(Keyboard::isKeyPressed(Keyboard::Escape))
            {
                window.close();
                isStop=true;
                start_cd=1000;
            }
            if(Keyboard::isKeyPressed(Keyboard::Space))
            {
                isStop=true;
                start_cd=1000;
            }
        }
        sBackStart.setColor(Color(255,255,255,100-i));
        window.clear();
        window.draw(sBackStart);
        window.display();
    }
    player.sprite.setPosition(50,790);
}

void Game::play(RenderWindow &window)
{
    menu(window);
    choosePlayer(window);
    player.playerInfo(playerName);
    txtName.setString(player.name);
    start(window);
    mBackground.play();
    player.sprite.setScale(0.3,0.3);
    while(window.isOpen()) update(window);
}

Game::~Game()
{
    //dtor
}
