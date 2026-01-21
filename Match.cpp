#pragma once
#include "Biblioteki.h"
#include "Match.h"

void GUI::BeginNewGame()
{
    SetupBasics();
    SetupLamps();
    SetupPaperdoll();
    SetupRWR();
    SetupWeapons();
    SetupCMSSegmentBar();
    SetupAAR();
}
void GUI::SetupBasics()
{
    TimeOfReturning = time(nullptr);
    RETURNTOMAINMENU = false;
    IsIntermission = false;
    AAR_HitsTaken = 0;
    AAR_ModulesDamaged = 0;
    AAR_ChaffsDeployed = 0;
    AAR_MissilesFired = 0;
    AAR_CurrentKills = 0;
    LeweMenu.setFillColor(sf::Color(147, 147, 147));
    PraweMenu.setFillColor(sf::Color(147, 147, 147));
    LeweMenu.setOutlineColor(sf::Color(90, 90, 90));
    PraweMenu.setOutlineColor(sf::Color(90, 90, 90));
    LeweMenu.setPosition(0, 0);
    LeweMenu.setSize(sf::Vector2f(LeftWall, ScreenHeight));
    PraweMenu.setPosition(RightWall, 0);
    PraweMenu.setSize(sf::Vector2f((ScreenWidth - GameWidth) / 2, ScreenHeight));
    LightFont.loadFromFile("./RES/AquireLight.otf");
    HeavyFont.loadFromFile("./RES/AquireBold.otf");
    RTM.setFont(HeavyFont); RTM.setString("Press ENTER to return to menu"); RTM.setCharacterSize(40); RTM.setFillColor(sf::Color(200, 200, 200));
    sf::FloatRect RTMbounds = RTM.getLocalBounds();
    RTM.setOrigin(
        RTMbounds.left + RTMbounds.width / 2.f,
        RTMbounds.top + RTMbounds.height / 2.f
    );
    RTM.setPosition(ScreenWidth / 2, ScreenHeight - 100);
}
void GUI::SetupLamps()
{
    ShieldTexture3.loadFromFile("./RES/ShieldRing3.png");
    ShieldTexture2.loadFromFile("./RES/ShieldRing2.png");
    ShieldTexture1.loadFromFile("./RES/ShieldRing1.png");
    ShieldTexture0.loadFromFile("./RES/ShieldRing0.png");
    ShieldSprite.setOrigin(200, 200);
    ShieldSprite.setPosition(225, 210);

    GEN.setFont(LightFont); THR.setFont(LightFont); WPS.setFont(LightFont); CMS.setFont(LightFont); HUL.setFont(LightFont);
    GEN.setString("SHIELD GEN"); THR.setString("THRUSTERS"); WPS.setString("WEAPON SYS"); CMS.setString("CHAFF SYS"); HUL.setString("HULL BREACH");
    GEN.setCharacterSize(50); THR.setCharacterSize(50); WPS.setCharacterSize(50); CMS.setCharacterSize(50); HUL.setCharacterSize(50);
    GEN.setFillColor(sf::Color::Black); THR.setFillColor(sf::Color::Black); WPS.setFillColor(sf::Color::Black); CMS.setFillColor(sf::Color::Black); HUL.setFillColor(sf::Color::Black);

    sf::FloatRect GENbounds = GEN.getLocalBounds();
    GEN.setOrigin(
        GENbounds.left + GENbounds.width / 2.f,
        GENbounds.top + GENbounds.height / 2.f
    );
    sf::FloatRect THRbounds = THR.getLocalBounds();
    THR.setOrigin(
        THRbounds.left + THRbounds.width / 2.f,
        THRbounds.top + THRbounds.height / 2.f
    );
    sf::FloatRect WPSbounds = WPS.getLocalBounds();
    WPS.setOrigin(
        WPSbounds.left + WPSbounds.width / 2.f,
        WPSbounds.top + WPSbounds.height / 2.f
    );
    sf::FloatRect CMSbounds = CMS.getLocalBounds();
    CMS.setOrigin(
        CMSbounds.left + CMSbounds.width / 2.f,
        CMSbounds.top + CMSbounds.height / 2.f
    );
    sf::FloatRect HULbounds = HUL.getLocalBounds();
    HUL.setOrigin(
        HULbounds.left + HULbounds.width / 2.f,
        HULbounds.top + HULbounds.height / 2.f
    );

    StatusLow.loadFromFile("./RES/StatusLow.png");
    StatusHigh.loadFromFile("./RES/StatusHigh.png");
    GeneratorLamp.setOrigin(200, 50);
    GeneratorLamp.setPosition(225, 580 - 70 - 15);
    GEN.setPosition(225, 580 - 70 - 15);
    ThrustersLamp.setOrigin(200, 50);
    ThrustersLamp.setPosition(225, 680 - 70 - 12);
    THR.setPosition(225, 680 - 70 - 12);
    WeaponsLamp.setOrigin(200, 50);
    WeaponsLamp.setPosition(225, 780 - 70 - 9);
    WPS.setPosition(225, 780 - 70 - 9);
    CMeasuresLamp.setOrigin(200, 50);
    CMeasuresLamp.setPosition(225, 880 - 70 - 6);
    CMS.setPosition(225, 880 - 70 - 6);
    HullLamp.setOrigin(200, 50);
    HullLamp.setPosition(225, 980 - 70 - 3);
    HUL.setPosition(225, 980 - 70 - 3);

}
void GUI::SetupPaperdoll()
{
    PaperdollClean.loadFromFile("./RES/PaperdollClean.png");
    PDClean.setTexture(PaperdollClean);

    PaperdollTHR.loadFromFile("./RES/PaperdollTHR.png");
    PDTHR.setTexture(PaperdollTHR);

    PaperdollCMS.loadFromFile("./RES/PaperdollCMS.png");
    PDCMS.setTexture(PaperdollCMS);

    PaperdollGEN.loadFromFile("./RES/PaperdollGEN.png");
    PDGEN.setTexture(PaperdollGEN);

    PaperdollWPN.loadFromFile("./RES/PaperdollWPN.png");
    PDWPN.setTexture(PaperdollWPN);

    PaperdollHUL.loadFromFile("./RES/PaperdollHUL.png");
    PDHUL.setTexture(PaperdollHUL);


    PDClean.setOrigin(150, 150);
    PDTHR.setOrigin(150, 150);
    PDCMS.setOrigin(150, 150);
    PDGEN.setOrigin(150, 150);
    PDWPN.setOrigin(150, 150);
    PDHUL.setOrigin(150, 150);

    PDClean.setPosition(225, 190);
    PDTHR.setPosition(225, 190);
    PDCMS.setPosition(225, 190);
    PDGEN.setPosition(225, 190);
    PDWPN.setPosition(225, 190);
    PDHUL.setPosition(225, 190);

    PDClean.setScale(250.f / 300.f, 250.f / 300.f);
    PDTHR.setScale(250.f / 300.f, 250.f / 300.f);
    PDCMS.setScale(250.f / 300.f, 250.f / 300.f);
    PDGEN.setScale(250.f / 300.f, 250.f / 300.f);
    PDWPN.setScale(250.f / 300.f, 250.f / 300.f);
    PDHUL.setScale(250.f / 300.f, 250.f / 300.f);

}
void GUI::SetupRWR()
{
    RWRHigh.loadFromFile("./RES/RWRHigh.png");
    RWRLow.loadFromFile("./RES/RWRLow.png");
    IMHigh.loadFromFile("./RES/MSLHigh.png");
    IMLow.loadFromFile("./RES/MSLLow.png");
    RWR.setOrigin(150, 150);
    IncomingMissile.setOrigin(150, 50);

    RWR.setPosition(ScreenWidth - 225, 160);
    IncomingMissile.setPosition(ScreenWidth - 225, 360);

    RADAR.setFont(LightFont); RADAR.setString("RADAR"); RADAR.setCharacterSize(50); RADAR.setFillColor(sf::Color::Black);
    sf::FloatRect RADARbounds = RADAR.getLocalBounds();
    RADAR.setOrigin(
        RADARbounds.left + RADARbounds.width / 2.f,
        RADARbounds.top + RADARbounds.height / 2.f
    );
    RADAR.setPosition(ScreenWidth - 225, 260);

    INBOUND.setFont(LightFont); INBOUND.setString("INBOUND"); INBOUND.setCharacterSize(50); INBOUND.setFillColor(sf::Color::Black);
    sf::FloatRect INBOUNDbounds = INBOUND.getLocalBounds();
    INBOUND.setOrigin(
        INBOUNDbounds.left + INBOUNDbounds.width / 2.f,
        INBOUNDbounds.top + INBOUNDbounds.height / 2.f
    );
    INBOUND.setPosition(ScreenWidth - 225, 360);
}
void GUI::SetupWeapons()
{
    WeaponHigh.loadFromFile("./RES/WeaponHigh.png");
    WeaponLow.loadFromFile("./RES/WeaponLow.png");
    MissileLoaded.setOrigin(100, 50);
    TargetLocked.setOrigin(100, 50);

    MissileLoaded.setPosition(ScreenWidth - 225 - 105, 500);
    TargetLocked.setPosition(ScreenWidth - 225 + 105, 500);

    MSLREADY.setFont(LightFont); MSLREADY.setString("RDY"); MSLREADY.setCharacterSize(50); MSLREADY.setFillColor(sf::Color::Black);
    sf::FloatRect MSLREADYbounds = MSLREADY.getLocalBounds();
    MSLREADY.setOrigin(
        MSLREADYbounds.left + MSLREADYbounds.width / 2.f,
        MSLREADYbounds.top + MSLREADYbounds.height / 2.f
    );
    MSLREADY.setPosition(ScreenWidth - 225 - 105, 500);

    TGTACQ.setFont(LightFont); TGTACQ.setString("LOCK"); TGTACQ.setCharacterSize(50); TGTACQ.setFillColor(sf::Color::Black);
    sf::FloatRect TGTACQbounds = TGTACQ.getLocalBounds();
    TGTACQ.setOrigin(
        TGTACQbounds.left + TGTACQbounds.width / 2.f,
        TGTACQbounds.top + TGTACQbounds.height / 2.f
    );
    TGTACQ.setPosition(ScreenWidth - 225 + 105, 500);
}
void GUI::SetupCMSSegmentBar()
{
    CMS1.setOrigin(200, 50);
    CMS1.setPosition(ScreenWidth - 225 + 144, 620);
    CMS1.setScale(70.f / 400.f, 50.f / 100.f);
    CMS2.setOrigin(200, 50);
    CMS2.setPosition(ScreenWidth - 225 + 72, 620);
    CMS2.setScale(70.f / 400.f, 50.f / 100.f);
    CMS3.setOrigin(200, 50);
    CMS3.setPosition(ScreenWidth - 225 + 0, 620);
    CMS3.setScale(70.f / 400.f, 50.f / 100.f);
    CMS4.setOrigin(200, 50);
    CMS4.setPosition(ScreenWidth - 225 - 72, 620);
    CMS4.setScale(70.f / 400.f, 50.f / 100.f);
    CMS5.setOrigin(200, 50);
    CMS5.setPosition(ScreenWidth - 225 - 144, 620);
    CMS5.setScale(70.f / 400.f, 50.f / 100.f);


    CMSREMAINING.setFont(LightFont); CMSREMAINING.setString("Countermeasures"); CMSREMAINING.setCharacterSize(30); CMSREMAINING.setFillColor(sf::Color::Black);
    sf::FloatRect CMSREMAININGbounds = CMSREMAINING.getLocalBounds();
    CMSREMAINING.setOrigin(
        CMSREMAININGbounds.left + CMSREMAININGbounds.width / 2.f,
        CMSREMAININGbounds.top + CMSREMAININGbounds.height / 2.f
    );
    CMSREMAINING.setPosition(ScreenWidth - 225, 580);

    HISCORE.setFont(LightFont); HISCORE.setCharacterSize(40); HISCORE.setString("HIGHSCORE " + to_string(HiKills)); HISCORE.setFillColor(sf::Color::White);
    sf::FloatRect HISCOREbounds = HISCORE.getLocalBounds();
    HISCORE.setOrigin(
        HISCOREbounds.left + HISCOREbounds.width / 2.f,
        HISCOREbounds.top + HISCOREbounds.height / 2.f
    );
    HISCORE.setPosition(ScreenWidth - 225, 700);

}
void GUI::SetupAAR()
{
    AAR_Backdrop.setFillColor(sf::Color(0, 0, 0, 200));
    AAR_Backdrop.setPosition(0, 0);
    AAR_Backdrop.setSize(sf::Vector2f(ScreenWidth, ScreenHeight));

    AAR.setFont(HeavyFont); AAR.setString("After Action Report"); AAR.setCharacterSize(70); AAR.setFillColor(sf::Color::White);
    sf::FloatRect AARbounds = AAR.getLocalBounds();
    AAR.setOrigin(
        AARbounds.left + AARbounds.width / 2.f,
        AARbounds.top + AARbounds.height / 2.f
    );
    AAR.setPosition(ScreenWidth / 2, 100);

    HITSTAKEN.setFont(LightFont); HITSTAKEN.setCharacterSize(40); HITSTAKEN.setString("Hits Taken I N"); HITSTAKEN.setFillColor(sf::Color::White);
    sf::FloatRect HITSTAKENbounds = HITSTAKEN.getLocalBounds();
    HITSTAKEN.setOrigin(
        HITSTAKENbounds.left + HITSTAKENbounds.width / 2.f,
        HITSTAKENbounds.top + HITSTAKENbounds.height / 2.f
    );
    HITSTAKEN.setPosition(ScreenWidth / 2, 200);

    MODULESDAMAGED.setFont(LightFont); MODULESDAMAGED.setCharacterSize(40); MODULESDAMAGED.setString("Internal Modules Damaged I N"); MODULESDAMAGED.setFillColor(sf::Color::White);
    sf::FloatRect MODULESDAMAGEDbounds = MODULESDAMAGED.getLocalBounds();
    MODULESDAMAGED.setOrigin(
        MODULESDAMAGEDbounds.left + MODULESDAMAGEDbounds.width / 2.f,
        MODULESDAMAGEDbounds.top + MODULESDAMAGEDbounds.height / 2.f
    );
    MODULESDAMAGED.setPosition(ScreenWidth / 2, 300);

    CMSDEPLOYED.setFont(LightFont); CMSDEPLOYED.setCharacterSize(40); CMSDEPLOYED.setString("Countermeasures Deployed I N"); CMSDEPLOYED.setFillColor(sf::Color::White);
    sf::FloatRect CMSDEPLOYEDbounds = CMSDEPLOYED.getLocalBounds();
    CMSDEPLOYED.setOrigin(
        CMSDEPLOYEDbounds.left + CMSDEPLOYEDbounds.width / 2.f,
        CMSDEPLOYEDbounds.top + CMSDEPLOYEDbounds.height / 2.f
    );
    CMSDEPLOYED.setPosition(ScreenWidth / 2, 400);

    MISSILESDEPLOYED.setFont(LightFont); MISSILESDEPLOYED.setCharacterSize(40); MISSILESDEPLOYED.setString("Missiles Fired I N"); MISSILESDEPLOYED.setFillColor(sf::Color::White);
    sf::FloatRect MISSILESDEPLOYEDbounds = MISSILESDEPLOYED.getLocalBounds();
    MISSILESDEPLOYED.setOrigin(
        MISSILESDEPLOYEDbounds.left + MISSILESDEPLOYEDbounds.width / 2.f,
        MISSILESDEPLOYEDbounds.top + MISSILESDEPLOYEDbounds.height / 2.f
    );
    MISSILESDEPLOYED.setPosition(ScreenWidth / 2, 500);

    KILLNUMBER.setFont(LightFont); KILLNUMBER.setCharacterSize(40); KILLNUMBER.setString("Destroyed Enemies I N"); KILLNUMBER.setFillColor(sf::Color::White);
    sf::FloatRect KILLNUMBERbounds = KILLNUMBER.getLocalBounds();
    KILLNUMBER.setOrigin(
        KILLNUMBERbounds.left + KILLNUMBERbounds.width / 2.f,
        KILLNUMBERbounds.top + KILLNUMBERbounds.height / 2.f
    );
    KILLNUMBER.setPosition(ScreenWidth / 2, 600);
}
void GUI::UpdateShieldDisplay(Player& gracz)
{
    switch (gracz.FetchShieldPower())
    {
    case 3:
        ShieldSprite.setTexture(ShieldTexture3);
        break;
    case 2:
        ShieldSprite.setTexture(ShieldTexture2);
        break;
    case 1:
        ShieldSprite.setTexture(ShieldTexture1);
        break;
    default:
        ShieldSprite.setTexture(ShieldTexture0);
        break;
    }
}
void GUI::UpdateDamageStatuses(Player& gracz)
{
    switch (gracz.FetchGeneratorStatus()) //GEN
    {
    case true:
        GeneratorLamp.setTexture(StatusHigh);
        break;
    case false:
        GeneratorLamp.setTexture(StatusLow);
        break;
    }

    switch (gracz.FetchThrustersStatus()) //THR
    {
    case true:
        ThrustersLamp.setTexture(StatusHigh);
        break;
    case false:
        ThrustersLamp.setTexture(StatusLow);
        break;
    }

    switch (gracz.FetchWeaponsStatus()) //WPS
    {
    case true:
        WeaponsLamp.setTexture(StatusHigh);
        break;
    case false:
        WeaponsLamp.setTexture(StatusLow);
        break;
    }

    switch (gracz.FetchCMESStatus()) // CMES 
    {
    case true:
        CMeasuresLamp.setTexture(StatusHigh);
        break;
    case false:
        CMeasuresLamp.setTexture(StatusLow);
        break;
    }

    switch (gracz.FetchHullStatus()) //HULL 
    {
    case true:
        HullLamp.setTexture(StatusHigh);
        break;
    case false:
        HullLamp.setTexture(StatusLow);
        break;
    }
}
void GUI::UpdatePlayerRWRStatuses(Player& gracz, EnemyMissile& msl)
{
    switch (gracz.IsTracked())
    {
    case true:
        RWR.setTexture(RWRHigh);
        if (msl.FetchActive())
            IncomingMissile.setTexture(IMHigh);
        else
            IncomingMissile.setTexture(IMLow);
        break;
    case false:
        RWR.setTexture(RWRLow);
        IncomingMissile.setTexture(IMLow);
        break;
    }
}
void GUI::UpdateWeaponStatus(Player& gracz, Enemy& foe)
{
    switch (gracz.FetchMissileLoaded())
    {
    case true:
        MissileLoaded.setTexture(WeaponHigh);
        break;
    case false:
        MissileLoaded.setTexture(WeaponLow);
        break;
    }

    switch (foe.IsTracked())
    {
    case true:
        TargetLocked.setTexture(WeaponHigh);
        break;
    case false:
        TargetLocked.setTexture(WeaponLow);
        break;
    }
}
void GUI::UpdateCMSStatus(Player& gracz)
{
    switch (gracz.FetchCMS())
    {
    case 0:
        CMS5.setTexture(StatusLow);
        CMS4.setTexture(StatusLow);
        CMS3.setTexture(StatusLow);
        CMS2.setTexture(StatusLow);
        CMS1.setTexture(StatusLow);
        break;
    case 1:
        CMS5.setTexture(StatusLow);
        CMS4.setTexture(StatusLow);
        CMS3.setTexture(StatusLow);
        CMS2.setTexture(StatusLow);
        CMS1.setTexture(StatusHigh);
        break;
    case 2:
        CMS5.setTexture(StatusLow);
        CMS4.setTexture(StatusLow);
        CMS3.setTexture(StatusLow);
        CMS2.setTexture(StatusHigh);
        CMS1.setTexture(StatusHigh);
        break;
    case 3:
        CMS5.setTexture(StatusLow);
        CMS4.setTexture(StatusLow);
        CMS3.setTexture(StatusHigh);
        CMS2.setTexture(StatusHigh);
        CMS1.setTexture(StatusHigh);
        break;
    case 4:
        CMS5.setTexture(StatusLow);
        CMS4.setTexture(StatusHigh);
        CMS3.setTexture(StatusHigh);
        CMS2.setTexture(StatusHigh);
        CMS1.setTexture(StatusHigh);
        break;
    default:
        CMS5.setTexture(StatusHigh);
        CMS4.setTexture(StatusHigh);
        CMS3.setTexture(StatusHigh);
        CMS2.setTexture(StatusHigh);
        CMS1.setTexture(StatusHigh);

    }
}
void GUI::DrawPaperdoll(sf::RenderTarget& target, Player& gracz)
{
    if (gracz.FetchGeneratorStatus())
    {
        target.draw(PDGEN);
    }
    if (gracz.FetchThrustersStatus())
    {
        target.draw(PDTHR);
    }
    if (gracz.FetchWeaponsStatus())
    {
        target.draw(PDWPN);
    }
    if (gracz.FetchCMESStatus())
    {
        target.draw(PDCMS);
    }
    if (gracz.FetchHullStatus())
    {
        target.draw(PDHUL);
    }

    target.draw(PDClean);

}
void GUI::CollectGameplayData(Player& p, Enemy& e)
{
    AAR_HitsTaken = p.AAR_HitsTaken();
    AAR_ModulesDamaged = p.AAR_ModulesDamaged();
    AAR_ChaffsDeployed = p.AAR_ChaffsDeployed();
    AAR_MissilesFired = p.AAR_MissilesFired();
    AAR_CurrentKills = e.AAR_CurrentKills();
    IsIntermission = e.FetchIntermission();
}
void GUI::DrawCombatHUD(sf::RenderTarget& target, Player& gracz)
{
    target.draw(ShieldSprite);

    target.draw(GeneratorLamp);
    target.draw(ThrustersLamp);
    target.draw(WeaponsLamp);
    target.draw(CMeasuresLamp);
    target.draw(HullLamp);

    target.draw(GEN);
    target.draw(THR);
    target.draw(WPS);
    target.draw(CMS);
    target.draw(HUL);

    target.draw(RWR);
    target.draw(IncomingMissile);
    target.draw(RADAR);
    target.draw(INBOUND);

    target.draw(MissileLoaded);
    target.draw(MSLREADY);
    target.draw(TargetLocked);
    target.draw(TGTACQ);

    target.draw(CMSREMAINING);
    target.draw(CMS1);
    target.draw(CMS2);
    target.draw(CMS3);
    target.draw(CMS4);
    target.draw(CMS5);

    target.draw(HISCORE);
    DrawPaperdoll(target, gracz);
}
void GUI::DrawAAR(sf::RenderTarget& target)
{
    KILLNUMBER.setString("Destroyed Enemies " + to_string(AAR_CurrentKills));
    MISSILESDEPLOYED.setString("Missiles Fired " + to_string(AAR_MissilesFired));
    CMSDEPLOYED.setString("Countermeasures Deployed " + to_string(AAR_ChaffsDeployed));
    MODULESDAMAGED.setString("Internal Modules Damaged " + to_string(AAR_ModulesDamaged));
    HITSTAKEN.setString("Hits Taken " + to_string(AAR_HitsTaken));
    target.draw(AAR_Backdrop);
    target.draw(AAR);
    target.draw(HITSTAKEN);
    target.draw(MODULESDAMAGED);
    target.draw(CMSDEPLOYED);
    target.draw(MISSILESDEPLOYED);
    target.draw(KILLNUMBER);
}
void GUI::DrawRTM(sf::RenderTarget& target, Player& gracz)
{
    target.draw(RTM);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter) and (time(nullptr) - TimeOfReturning > 3.f))
    {
        if (HiKills < AAR_CurrentKills)
        {
            SetNewRecord();
        }
        RETURNTOMAINMENU = true;
    }

}
bool GUI::GM_ExitMatch()
{
    return RETURNTOMAINMENU;
}
void GUI::GM_OverrideExitMatch(bool newValue)
{
    RETURNTOMAINMENU = false;
}
void GUI::GM_OverrideIntermission(bool newValue)
{
    IsIntermission = false;
}
void GUI::render(sf::RenderTarget& target, Player& gracz, EnemyMissile& msl, Enemy& foe)
{
    UpdateShieldDisplay(gracz);
    UpdateDamageStatuses(gracz);
    UpdatePlayerRWRStatuses(gracz, msl);
    UpdateWeaponStatus(gracz, foe);
    UpdateCMSStatus(gracz);
    CollectGameplayData(gracz, foe);
    target.draw(PraweMenu);
    target.draw(LeweMenu);

    if (gracz.FetchIsAlive())
    {
        DrawCombatHUD(target, gracz);
        if (IsIntermission)
        {
            DrawRTM(target, gracz);
        }
    }
    else
    {
        DrawAAR(target);
        DrawRTM(target, gracz);

    }
}
void GUI::SetNewRecord()
{
    HiKills = AAR_CurrentKills;
    ofstream Zapis("./SAVE/HighScores.txt");
    Zapis << HiKills;
    Zapis.close();
}