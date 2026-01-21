#pragma once
#include "Biblioteki.h"
#include "Missile.h"
class PlayerMissile;
class EnemyMissile;
class Player;

struct MapPosition
{
    float x;
    float y;
};

class Enemy
{
private:
    int RotationConstant = 2;
    int SpeedConstant = 3;
    float TimeToChangeAI = 3;
    float MovementClock = 1;

    float CMSCooldown = 1;
    float MissileCooldown = 7;
    float LockAttemptCooldown = 0.5;
    float ShieldRechargeTime = 10;
    float IntermissionTime = 5;
    //---------------------
    sf::Texture EnemyTexture;
    sf::Sprite EnemySprite;
    
    sf::CircleShape Shield;

    float PosX, PosY, Rot;

    //status statku

    int HP;
    bool ISALIVE;
    bool SelfLocked;  //!!!!!


    MapPosition Positions[4];
    int temp;
    float AngleOfAttack;
    int AI;
    float TemporaryStalkValue;
    bool ChangeOfStalkValue;
    bool RECHARGINGSHIELDS;
    bool Intermision;
    time_t AITimer;
    time_t ActionTimer;

    time_t LastCMSAttemptTime;
    time_t LockAttemptTimer;
    time_t TimeOfMissileLaunch;
    time_t ShieldRechargeTimer;

    time_t TimeOfDeath;

    //AAR
    int CurrentKills;
public:
    vector<CMS> activeCMS;
    Enemy() : Shield(20.f)
    {
        CreateNewGame();
    }
    void CreateNewGame();
    void SpawnProtocol();
    void AICalm();
    void AIEvasive();
    void AIKamikaze(Player& tgt, EnemyMissile& msl);
    void AIStalk(Player& tgt, EnemyMissile& msl);
    void AIBehavior(Player& tgt, EnemyMissile& msl);
    void TravelTo(float PX, float PY);
    void AttemptLock(Player& tgt);
    void render(sf::RenderTarget& target);
    void RotateLeft();
    void RotateRight();
    void MoveForward();
    void MoveBackwards();
    void ForceFixPosition();
    float getX();
    float getY();
    float getSize();
    bool IsTracked();
    void OverrideTargetLock(bool newStatus);
    bool IsAlive();
    void LowerHP();
    void InitiateCombat(EnemyMissile& msl, Player& tgt);
    bool AttemptPlayerLock(Player& tgt);
    void DeployCMS();
    void AttemptFire(EnemyMissile& msl, Player& tgt);
    void ShieldAction();
    void NextWave();
    bool FetchIntermission();

    //AAR
    int AAR_CurrentKills();
};

