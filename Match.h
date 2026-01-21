#pragma once
#include "Biblioteki.h"
#include "Player.h"
#include "Missile.h"
extern int HiKills;
class GUI
{
private:
    sf::Font LightFont;
    sf::Font HeavyFont;
    //PAPERDOLL###
        //SHIELD RING
        sf::Texture ShieldTexture3;
        sf::Texture ShieldTexture2;
        sf::Texture ShieldTexture1;
        sf::Texture ShieldTexture0;
        sf::Sprite ShieldSprite;
        //PAPERDOLL SHIP
        sf::Texture PaperdollClean;
        sf::Sprite PDClean;
        sf::Texture PaperdollTHR;
        sf::Sprite PDTHR;
        sf::Texture PaperdollCMS;
        sf::Sprite PDCMS;
        sf::Texture PaperdollGEN;
        sf::Sprite PDGEN;
        sf::Texture PaperdollHUL;
        sf::Sprite PDHUL;
        sf::Texture PaperdollWPN;
        sf::Sprite PDWPN;
    //STATUS INDICATORS
        sf::Texture StatusLow;
        sf::Texture StatusHigh;
        sf::Sprite GeneratorLamp;
        sf::Text GEN;
        sf::Sprite ThrustersLamp;
        sf::Text THR;
        sf::Sprite WeaponsLamp;
        sf::Text WPS;
        sf::Sprite CMeasuresLamp;
        sf::Text CMS;
        sf::Sprite HullLamp;
        sf::Text HUL;
    //WEAPON SYSTEMS INDICATORS
        sf::Texture RWRHigh;
        sf::Texture RWRLow;
        sf::Sprite RWR;
        sf::Text RADAR;
        sf::Texture IMHigh;
        sf::Texture IMLow;
        sf::Sprite IncomingMissile;
        sf::Text INBOUND;
        sf::Texture WeaponHigh;
        sf::Texture WeaponLow;
        sf::Sprite MissileLoaded;
        sf::Text MSLREADY;
        sf::Sprite TargetLocked;
        sf::Text TGTACQ;
    //CMS - segment bar
        sf::Text CMSREMAINING;
        sf::Sprite CMS1;
        sf::Sprite CMS2;
        sf::Sprite CMS3;
        sf::Sprite CMS4;
        sf::Sprite CMS5;
    //RESZTA
    sf::RectangleShape LeweMenu;
    sf::RectangleShape PraweMenu;
        sf::RectangleShape AAR_Backdrop;
        sf::Text AAR;
        sf::Text HITSTAKEN;
        sf::Text MODULESDAMAGED;
        sf::Text CMSDEPLOYED;
        sf::Text MISSILESDEPLOYED;
        sf::Text KILLNUMBER;
        sf::Text HISCORE;
    sf::Text RTM;

    float LeftWall = (ScreenWidth - GameWidth) / 2;
    float RightWall = ScreenWidth - ((ScreenWidth - GameWidth) / 2);

    //AAR
    int AAR_HitsTaken;
    int AAR_ModulesDamaged;
    int AAR_ChaffsDeployed;
    int AAR_MissilesFired;
    int AAR_CurrentKills;
    //GAMEPLAY-WISE
    bool IsIntermission;
    bool RETURNTOMAINMENU; //################ MAIN MENU
    time_t TimeOfReturning;
public:
    GUI()
    {
        BeginNewGame();
    }
    void BeginNewGame();
    void SetupBasics();
    void SetupLamps();
    void SetupPaperdoll();
    void SetupRWR();
    void SetupWeapons();
    void SetupCMSSegmentBar();
    void SetupAAR();
    void UpdateShieldDisplay(Player& gracz);
    void UpdateDamageStatuses(Player& gracz);
    void UpdatePlayerRWRStatuses(Player& gracz, EnemyMissile& msl);
    void UpdateWeaponStatus(Player& gracz, Enemy& foe);
    void UpdateCMSStatus(Player& gracz);
    void DrawPaperdoll(sf::RenderTarget& target, Player& gracz);
    void CollectGameplayData(Player& p, Enemy& e);
    void DrawCombatHUD(sf::RenderTarget& target, Player& gracz);
    void DrawAAR(sf::RenderTarget& target);
    void DrawRTM(sf::RenderTarget& target, Player& gracz);
    bool GM_ExitMatch();
    void GM_OverrideExitMatch(bool newValue);
    void GM_OverrideIntermission(bool newValue);
    void render(sf::RenderTarget& target, Player& gracz, EnemyMissile& msl, Enemy& foe);
    void SetNewRecord();
};