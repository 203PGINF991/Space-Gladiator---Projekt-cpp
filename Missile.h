#pragma once
#include "Biblioteki.h"
#include "CMS.h"
class Enemy;
class Player;

class PlayerMissile
{
private:
    int RotationConstant = 2, SpeedConstant = 3, Acceleration = 1, lifetime = 7;
	bool active;
	float PosX, PosY, Rot;

	sf::Texture MissileTexture;
	sf::Sprite MissileSprite;

    time_t TimeOfLaunch;

    CMS Explosion;
public:
	PlayerMissile()
	{
        CreateNewGame();
	}
    void CreateNewGame()
    {
        MissileTexture.loadFromFile("./RES/Missile.png");
        MissileSprite.setTexture(MissileTexture);
        MissileSprite.setOrigin(MissileSprite.getTextureRect().width / 2, MissileSprite.getTextureRect().height / 2);

        active = false;
        PosX = 0;
        PosY = 0;
        Rot = 0;
    }
    bool CheckCollision(Enemy& tgt);
    void Track(Enemy& tgt);
    void trigger(float X, float Y, float R);
    void render(sf::RenderTarget& target, Enemy& tgt);
    void Detonate(sf::RenderTarget& target, Enemy& tgt);
    void RotateLeft();
    void RotateRight();
    void MoveForward();
    void MoveBackwards();
    void ForceFixPosition();
    bool FetchActive();
};

class EnemyMissile
{
private:
    int RotationConstant = 2, SpeedConstant = 3, Acceleration = 1, lifetime = 7;
    bool active;
    float PosX, PosY, Rot;

    sf::Texture MissileTexture;
    sf::Sprite MissileSprite;

    time_t TimeOfLaunch;

    CMS Explosion;
public:
    EnemyMissile()
    {
        CreateNewGame();
    }
    void CreateNewGame()
    {
        MissileTexture.loadFromFile("./RES/Missile.png");
        MissileSprite.setTexture(MissileTexture);
        MissileSprite.setOrigin(MissileSprite.getTextureRect().width / 2, MissileSprite.getTextureRect().height / 2);

        active = false;
        PosX = 0;
        PosY = 0;
        Rot = 0;
    }
    bool CheckCollision(Player& tgt);
    void Track(Player& tgt);
    void trigger(float X, float Y, float R);
    void render(sf::RenderTarget& target, Player& tgt);
    void Detonate(sf::RenderTarget& target, Player& tgt);
    void RotateLeft();
    void RotateRight();
    void MoveForward();
    void MoveBackwards();
    void ForceFixPosition();
    bool FetchActive();
    void OverrideActive(bool newValue);
};