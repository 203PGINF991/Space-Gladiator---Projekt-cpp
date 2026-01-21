#pragma once
#include "Biblioteki.h"
#include "CMS.h"
#include "Enemy.h"
#include "Missile.h"
class Enemy;
class PlayerMissile;
class Player
{
private:
    //INITIAL VALUES:
    int RotationConstant = 2;
    int SpeedConstant = 3;
    float SelfLockDuration = 5;
    float CMSRegenTime = 5;
    float RepairAttmeptCooldown = 10;
    float MissileCooldown = 7;
    float ShieldGeneratorSpeed = 10;
    //---------------------
    sf::Texture PlayerTexture;
    sf::Sprite PlayerSprite;

    sf::CircleShape InnerShield;
    sf::CircleShape MiddleShield;
    sf::CircleShape OuterShield;

    float PosX, PosY, Rot;

    //status statku
    bool GeneratorDamaged;
    bool ThrustersDamaged;
    bool WeaponsDamaged;
    bool CMSDamaged;
    bool HullDamaged;

    float ThrustPower;
    int ShieldPower;
    int Countermeasures;
    bool MissileLoaded;
    bool PlayerLocked; //RWR
    bool DEPLOYEDCMS;
    bool GENERATINGSHIELDS;

    bool ISALIVE;
    time_t TimeOfTargetting;
    time_t TimeOfLastGainedCMS;
    time_t LastAttemptedRepairTime;
    time_t LastFiredMissileTime;
    time_t LastAddedShieldTime;


    //			AAR
    int HitsTaken;
    int ModulesDamaged;
    int ChaffsDeployed;
    int MissilesFired;
public:
    Player() : InnerShield(20.f), MiddleShield(22.f), OuterShield(24.f)
    {
        CreateNewGame();
    }
    void CreateNewGame();
    vector<CMS> activeCMS;
    void render(sf::RenderTarget& target);
    void ShieldAction();
    void ReloadMissile();
    void UpdateCMSCount();
    void UpdateSelfLockStatus();
    void RotateLeft();
    void RotateRight();
    void MoveForward();
    void MoveBackwards();
    void MoveRightSide();
    void MoveLeftSide();
    void ForceFixPosition();
    float getX();
    float getY();
    float getR();
    void OverridePlayerLock(bool newStatus);
    void DeployCMS();
    void AttemptFire(PlayerMissile& msl, Enemy& tgt);
    float getSize();
    bool IsTracked();
    void LowerHP();
    int FetchShieldPower();
    void InflictRandomDamage();
    void RepairRandomDamage(); //UZUPE£NIÆ
    bool FetchThrustersStatus();
    bool FetchGeneratorStatus();
    bool FetchWeaponsStatus();
    bool FetchCMESStatus();
    bool FetchHullStatus();
    bool FetchMissileLoaded();
    int FetchCMS();
    bool FetchIsAlive();

    //AAR
    int AAR_HitsTaken();
    int AAR_ModulesDamaged();
    int AAR_ChaffsDeployed();
    int AAR_MissilesFired();
};