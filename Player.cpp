#pragma once
#include "Biblioteki.h"
#include "Player.h"
//#include "CMS.h"
//#include "Missile.h"
    
    void Player::render(sf::RenderTarget& target)
    {
        if (!ISALIVE) return;
        PlayerSprite.setRotation(Rot);
        PlayerSprite.setPosition(PosX, PosY);
        target.draw(PlayerSprite);

        UpdateSelfLockStatus();
        UpdateCMSCount();
        ReloadMissile();
        for (auto& cms : activeCMS) {
            cms.SelfUpdate();
            cms.render(target);
        }

        InnerShield.setPosition(PosX, PosY);
        OuterShield.setPosition(PosX, PosY);
        MiddleShield.setPosition(PosX, PosY);
        
        switch (ShieldPower)
        {
        case 3:
            target.draw(OuterShield);
        case 2:
            target.draw(MiddleShield);
        case 1:
            target.draw(InnerShield);
        default:
            break;
        }
        
        RepairRandomDamage();
        ShieldAction();
    }
    void Player::CreateNewGame()
    {
        {
            ISALIVE = true;
            PlayerTexture.loadFromFile("./RES/Friend.png");
            PlayerSprite.setTexture(PlayerTexture);
            PlayerSprite.setOrigin(PlayerSprite.getTextureRect().width / 2, PlayerSprite.getTextureRect().height / 2);

            PosX = 500;
            PosY = 500;
            Rot = 0;
            TimeOfTargetting = 0;
            TimeOfLastGainedCMS = 0;
            LastAttemptedRepairTime = 0;
            DEPLOYEDCMS = false;
            GENERATINGSHIELDS = false;
            GeneratorDamaged = false;
            ThrustersDamaged = false;
            WeaponsDamaged = false;
            CMSDamaged = false;
            HullDamaged = false;

            ThrustPower = 1;
            ShieldPower = 3;
            Countermeasures = 5;
            MissileLoaded = false;
            PlayerLocked = false;


            InnerShield.setFillColor(sf::Color(0, 0, 0, 0));
            MiddleShield.setFillColor(sf::Color(0, 0, 0, 0));
            OuterShield.setFillColor(sf::Color(0, 0, 0, 0));

            InnerShield.setOutlineColor(sf::Color(153, 217, 234));
            MiddleShield.setOutlineColor(sf::Color(0, 162, 232));
            OuterShield.setOutlineColor(sf::Color(63, 72, 204));

            InnerShield.setOutlineThickness(2.f);
            MiddleShield.setOutlineThickness(2.f);
            OuterShield.setOutlineThickness(2.f);

            InnerShield.setOrigin(20, 20);
            MiddleShield.setOrigin(22, 22);
            OuterShield.setOrigin(24, 24);

            //AAR
            HitsTaken = 0;
            ModulesDamaged = 0;
            ChaffsDeployed = 0;
            MissilesFired = 0;
        }
    }
    void Player::ShieldAction()
    {
        if (ShieldPower > 3) ShieldPower = 3;
        if (ShieldPower <0) ShieldPower = 0;
        if (!ISALIVE) return;
        if (GENERATINGSHIELDS)
        {
            if (time(nullptr) - LastAddedShieldTime > ShieldGeneratorSpeed)
            {
                LastAddedShieldTime = time(nullptr);
                ShieldPower++;
            }
            if (ShieldPower == 3) GENERATINGSHIELDS = false;
        }
    }

    void Player::ReloadMissile()
    {
        if (!ISALIVE) return;
        if (!MissileLoaded)
        {
            if (time(nullptr) - LastFiredMissileTime > MissileCooldown)
                MissileLoaded = true;
        }
    }
    void Player::UpdateCMSCount()
    {
        if (!ISALIVE) return;
        if (time(nullptr) - TimeOfLastGainedCMS > CMSRegenTime)
        {
            TimeOfLastGainedCMS = time(nullptr);
            if (Countermeasures < 5)
            {
                Countermeasures++;
            }
        }
    }
    void Player::UpdateSelfLockStatus()
    {
        if (!ISALIVE) return;
        if (TimeOfTargetting != 0)
        {
            if (time(nullptr) - TimeOfTargetting > SelfLockDuration)
            {
                OverridePlayerLock(false);
                cout << "ZGUBIONO GRACZA" << endl;
                TimeOfTargetting = 0;
            }

            if (DEPLOYEDCMS)
            {
                DEPLOYEDCMS = false;
                OverridePlayerLock(false);
                cout << "ZASTOSOWANO CMS, STRACONO GRACZA" << endl;
                TimeOfTargetting = 0;
            }
        }
        DEPLOYEDCMS = false;
    }
    void Player::RotateLeft()
    {

        Rot = Rot - (ThrustPower * RotationConstant);
        Rot = fmod(Rot, 360.f);
    }
    void Player::RotateRight()
    {
        Rot = Rot + (ThrustPower * RotationConstant);
        Rot = fmod(Rot, 360.f);
    }

    void Player::MoveForward()
    {
        PosX = PosX + ThrustPower* SpeedConstant * sin(Rot * (PI / 180));
        PosY = PosY - ThrustPower * SpeedConstant * cos(Rot * (PI / 180));
        ForceFixPosition();
    }

    void Player::MoveBackwards()
    {
        PosX = PosX - 0.5 * ThrustPower * SpeedConstant * sin(Rot * (PI / 180));
        PosY = PosY + 0.5 * ThrustPower * SpeedConstant * cos(Rot * (PI / 180));
        ForceFixPosition();
    }

    void Player::MoveRightSide()
    {
        PosX = PosX - 0.5 * ThrustPower * SpeedConstant * cos(Rot * (PI / 180));
        PosY = PosY - 0.5 * ThrustPower * SpeedConstant * sin(Rot * (PI / 180));
        ForceFixPosition();
    }

    void Player::MoveLeftSide()
    {
        PosX = PosX + 0.5 * ThrustPower * SpeedConstant * cos(Rot * (PI / 180));
        PosY = PosY + 0.5 * ThrustPower * SpeedConstant * sin(Rot * (PI / 180));
        ForceFixPosition();
    }
    void Player::ForceFixPosition()
    {
        if (PosX > ScreenWidth - ((ScreenWidth - GameWidth) / 2))
            PosX = ScreenWidth - ((ScreenWidth - GameWidth) / 2);
        if (PosX < (ScreenWidth - GameWidth) / 2)
            PosX = (ScreenWidth - GameWidth) / 2;
        if (PosY < 0)
            PosY = 0;
        if (PosY > GameHeight)
            PosY = GameHeight;
    }
    float Player::getX()
    {
        return PosX;
    }
    float Player::getY()
    {
        return PosY;
    }
    float Player::getR()
    {
        return Rot;
    }

    void Player::OverridePlayerLock(bool newStatus)
    {
        TimeOfTargetting = time(nullptr);
        PlayerLocked = newStatus;
    }

    void Player::DeployCMS()
    {
        if (!ISALIVE) return;
        if (Countermeasures > 0 and !CMSDamaged) {
            DEPLOYEDCMS = true;
            ChaffsDeployed++;
            Countermeasures--;
            CMS temp;
            temp.Deploy(PosX,PosY);
            activeCMS.push_back(temp);
        }
    }
    void Player::AttemptFire(PlayerMissile& msl, Enemy& tgt)
    {
        if (!ISALIVE) return;
        if (tgt.IsTracked() and !msl.FetchActive() and !WeaponsDamaged)
        {
            if (MissileLoaded)
            {
                MissileLoaded = false;
                LastFiredMissileTime = time(nullptr);
                msl.trigger(PosX, PosY, Rot);
                MissilesFired++;
            }
        }
    }
    float Player::getSize()
    {
        return PlayerSprite.getTextureRect().width;
    }
    bool Player::IsTracked()
    {
        return PlayerLocked;
    }
    void Player::LowerHP()
    {
        if (!ISALIVE) return;
        HitsTaken++;
        GENERATINGSHIELDS = false;
        if (ShieldPower > 0)
        {
            if (ShieldPower < 3) InflictRandomDamage();

            ShieldPower--;
            if (ShieldPower == 0)
            {
                GENERATINGSHIELDS = true;
                LastAddedShieldTime = time(nullptr);
            }
        }
        else
        {
            if (HullDamaged)
            {
                ISALIVE = false; //################################################### DEATH COMES FOR ALL ################################################
            }
            else
            {
                HullDamaged = true;
            }
        }
    }
    void Player::InflictRandomDamage()
    {
        if (!ISALIVE) return;
        switch (rand() % 4)
        {
            case 0:
                if (!GeneratorDamaged) ModulesDamaged++;
                GeneratorDamaged = true;
                ShieldPower = 0;
                GENERATINGSHIELDS = false;
                break;
            case 1:
                if (!ThrustersDamaged) ModulesDamaged++;
                ThrustersDamaged = true;
                ThrustPower = 0.5;
                break;
            case 2:
                if (!WeaponsDamaged) ModulesDamaged++;
                WeaponsDamaged = true;
                break;
            case 3:
                if (!CMSDamaged) ModulesDamaged++;
                CMSDamaged = true;
                break;
        }
    }
    void Player::RepairRandomDamage()
    {
        if (!ISALIVE) return;
        if(GeneratorDamaged or ThrustersDamaged or WeaponsDamaged or CMSDamaged)
        if (time(nullptr)- LastAttemptedRepairTime > RepairAttmeptCooldown)
        {
            LastAttemptedRepairTime = time(nullptr);
            switch (rand() % 4)
            {
            case 0:
                GeneratorDamaged = false; 
                GENERATINGSHIELDS = true;
                break;
            case 1:
                ThrustersDamaged = false;
                ThrustPower = 1;
                break;
            case 2:
                WeaponsDamaged = false; 
                break;
            case 3:
                CMSDamaged = false;
                break;
            }
        }
    }



    int Player::FetchShieldPower()
    {
        return ShieldPower;
    };

    bool Player::FetchThrustersStatus()
    {
        return ThrustersDamaged;
    }
    ;
    bool Player::FetchGeneratorStatus()
    {
        return GeneratorDamaged;
    }
    bool Player::FetchWeaponsStatus()
    {
        return WeaponsDamaged;
    }
    bool Player::FetchCMESStatus()
    {
        return CMSDamaged;
    }
    bool Player::FetchHullStatus()
    {
        return HullDamaged;
    }
    bool Player::FetchMissileLoaded()
    {
        return MissileLoaded;
    }
    int Player::FetchCMS()
    {
        return Countermeasures;
    }
    bool Player::FetchIsAlive()
    {
        return ISALIVE;
    }

    

    //################# AAR ############################
    int Player::AAR_HitsTaken()
    {
        return HitsTaken;
    }
    
    int Player::AAR_ModulesDamaged()
    {
        return ModulesDamaged;
    }
    int Player::AAR_ChaffsDeployed()
    {
        return ChaffsDeployed;
    }
    int Player::AAR_MissilesFired()
    {
        return MissilesFired;
    }