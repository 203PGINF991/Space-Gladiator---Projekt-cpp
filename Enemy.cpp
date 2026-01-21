#pragma once
#include "Biblioteki.h"
#include "Enemy.h"
#include "Match.h"
#include "Player.h"
    void Enemy::CreateNewGame()
    {
        srand(time(0));
        EnemyTexture.loadFromFile("./RES/Foe.png");
        EnemySprite.setTexture(EnemyTexture);
        EnemySprite.setOrigin(EnemySprite.getTextureRect().width / 2, EnemySprite.getTextureRect().height / 2);

        SpawnProtocol();

        //AAR
        CurrentKills = 0;
    }
    void Enemy::SpawnProtocol()
    {
        if (CurrentKills == 0)
        {
            PosX = ScreenWidth / 2;
            PosY = ScreenHeight / 2;
            Rot = 90;
        }
        else
        {
            PosX = (ScreenWidth - GameWidth) / 2 + fmod(rand(), GameWidth);
            PosY = (ScreenHeight - GameHeight) / 2 + fmod(rand(), GameHeight);
            Rot = fmod(rand(), 360);
        }
        Intermision = false;
        ShieldRechargeTimer = 0;
        RECHARGINGSHIELDS = false;
        ChangeOfStalkValue = false;
        LockAttemptTimer = 0;
        LastCMSAttemptTime = 0;
        TimeOfMissileLaunch = 0;
        Shield.setFillColor(sf::Color(0, 0, 0, 0));
        Shield.setOutlineColor(sf::Color::Blue);
        Shield.setOutlineThickness(2.f);
        Shield.setOrigin(20, 20);

        ISALIVE = true;
        SelfLocked = false;
        HP = 2;

        for (int i = 0; i < 4; i++)
        {
            Positions[i].x = (ScreenWidth - GameWidth) / 2 + 50 + fmod(rand(), GameWidth - 100);
            Positions[i].y = (ScreenHeight - GameHeight) / 2 + 50 + fmod(rand(), GameHeight - 100);
        }
    }
    void Enemy::AICalm()
    {
        TravelTo(Positions[temp].x, Positions[temp].y);

        if (time(nullptr) - ActionTimer > MovementClock + (2 - rand() % 5))
        {
            int temp = rand() % 4;
            ActionTimer = time(nullptr);
        }
    }

    void Enemy::AIEvasive()
    {
        switch (temp)
        {
        case 0:
            RotateRight();
            MoveForward();
            break;
        case 1:
            RotateLeft();
            MoveForward();
            break;
        default:
            MoveForward();
        }

        if (time(nullptr) - ActionTimer > MovementClock + (2 - rand() % 5))
        {
            int temp = rand() % 2;
            ActionTimer = time(nullptr);
        }
    }

    void Enemy::AIKamikaze(Player& tgt, EnemyMissile& msl)
    {
        float dx = tgt.getX() - PosX;
        float dy = tgt.getY() - PosY;

        AngleOfAttack = fmod((90.f - atan2(dy, dx) * 180.f / PI), 360.f);
        if (fmod(AngleOfAttack - Rot, 360.f) < 180.f)
        {
            RotateRight();
        }
        else
        {
            RotateLeft();
        }
        MoveForward();
        InitiateCombat(msl, tgt);
    }

    void Enemy::AIStalk(Player& tgt, EnemyMissile& msl)
    {
        float dx = tgt.getX() - PosX;
        float dy = tgt.getY() - PosY;
        if (ChangeOfStalkValue == false)
        {
            TemporaryStalkValue = 300 + (rand() % 200 - 100);
            ChangeOfStalkValue = true;
        }

        AngleOfAttack = fmod((90.f - atan2(dy, dx) * 180.f / PI), 360.f);
        if (fmod(AngleOfAttack - Rot, 360.f) > 180.f)
        {
            RotateLeft();
        }
        else
        {
            RotateRight();
        }
        
        if (sqrtf(dx * dx + dy * dy) < TemporaryStalkValue)
        {
            MoveBackwards();
            TemporaryStalkValue = TemporaryStalkValue + 50;
        }
        else
            MoveForward();
            
        InitiateCombat(msl, tgt);
    }

    void Enemy::TravelTo(float PX, float PY)
    {
        float dx = PX - PosX;
        float dy = PY - PosY;

        AngleOfAttack = fmod((90.f - atan2(dy, dx) * 180.f / PI), 360.f);
        if (fmod(AngleOfAttack - Rot, 360.f) < 180.f)
        {
            RotateRight();
        }
        else
        {
            RotateLeft();
        }
        MoveForward();
    }

    void Enemy::AIBehavior(Player& tgt, EnemyMissile& msl)
    {
        if (HP > 0)
        {
            if (time(nullptr) - AITimer > TimeToChangeAI + (2 - rand() % 5))
            {
                AITimer = time(nullptr);
                AI = rand() % 5;
                ChangeOfStalkValue = false;
                ActionTimer = time(nullptr);
            }
            switch (AI)
            {
            case 0:
                AICalm();
                break;
            case 1:
                AIKamikaze(tgt, msl);
                break;
            case 2:
                AIEvasive();
                break;
            default:
                AIStalk(tgt, msl);
            }
        }
    }
    void Enemy::AttemptLock(Player& tgt)
    {
        if (rand() % 100 < 20)
        {
            tgt.OverridePlayerLock(true);
        }
    }
    void Enemy::render(sf::RenderTarget& target)
    {
        EnemySprite.setRotation(-Rot);
        EnemySprite.setPosition(PosX, PosY);
        Shield.setPosition(PosX, PosY);
        for (auto& cms : activeCMS) {
            cms.SelfUpdate();
            cms.render(target);
        }
        switch (HP)
        {
        case 2:
            target.draw(Shield);
        case 1:
            target.draw(EnemySprite);
            break;
        default:
            if (ISALIVE)
            {
                ISALIVE = false;
                TimeOfDeath = time(nullptr);
                CurrentKills++;
            }
                
        }
        ShieldAction();
        DeployCMS();
        NextWave();
    }

    void Enemy::RotateLeft()
    {
        Rot = Rot + (RotationConstant);
        Rot = fmod(Rot, 360.f);

    }
    void Enemy::RotateRight()
    {
        Rot = Rot - (RotationConstant);
        Rot = fmod(Rot, 360.f);
    }

    void Enemy::MoveForward()
    {
        PosX = PosX + SpeedConstant * sin(-Rot * (PI / 180));
        PosY = PosY - SpeedConstant * cos(-Rot * (PI / 180));
        ForceFixPosition();
    }

    void Enemy::MoveBackwards()
    {
        PosX = PosX - 0.5 * SpeedConstant * sin(-Rot * (PI / 180));
        PosY = PosY + 0.5 * SpeedConstant * cos(-Rot * (PI / 180));
        ForceFixPosition();
    }
    void Enemy::ForceFixPosition()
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
    float Enemy::getX()
    {
        return PosX;
    }
    float Enemy::getY()
    {
        return PosY;
    }
    bool Enemy::IsTracked()
    {
        return SelfLocked;
    }
    float Enemy::getSize()
    {
        return EnemySprite.getTextureRect().width;
    }
    void Enemy::OverrideTargetLock(bool newStatus)
    {
        SelfLocked = newStatus;
    }
    bool Enemy::IsAlive()
    {
        return ISALIVE;
    }
    void Enemy::LowerHP()
    {
        HP--;
        ShieldRechargeTimer = time(nullptr);
        RECHARGINGSHIELDS = true;
    }
    void Enemy::InitiateCombat(EnemyMissile& msl, Player& tgt)
    {
        if (!tgt.FetchIsAlive()) return;
        if (!tgt.IsTracked())
        {
            AttemptPlayerLock(tgt);
        }

        if (tgt.IsTracked())
        {
            if (fmod(AngleOfAttack - Rot, 360.f) < 190.f and fmod(AngleOfAttack - Rot, 360.f) > 170.f)
            {
                AttemptFire(msl, tgt);
            }
        }
    }
    bool  Enemy::AttemptPlayerLock(Player& tgt)
    {
        if (!tgt.FetchIsAlive()) return false;
        cout << ".";
        if (time(nullptr) - LockAttemptTimer > LockAttemptCooldown)
        {
            cout << endl;
            LockAttemptTimer = time(nullptr);
            int temp = rand() % 100;
            cout << "PLAYER LOCK =    wylosowalem "<<temp << endl;
            if (temp < 25)
            {
                tgt.OverridePlayerLock(true);
                cout << "ZLAPANO" << endl;
                return true;
            }
        }
        return false;
    }
    void  Enemy::DeployCMS()
    {
        if (time(nullptr) - LastCMSAttemptTime > CMSCooldown)
        {
            if (SelfLocked)
            {
                int temp = rand() % 100;
                LastCMSAttemptTime = time(nullptr);
                    if (temp < 40)
                    {
                            CMS temp;
                            temp.Deploy(PosX, PosY);
                            activeCMS.push_back(temp);
                            SelfLocked = false;
                    }
            }
        }
    }
    void  Enemy::AttemptFire(EnemyMissile& msl, Player& tgt)
    {
        if(time(nullptr)-TimeOfMissileLaunch>MissileCooldown)
            if (tgt.IsTracked() and !msl.FetchActive())
            {
                msl.trigger(PosX, PosY, 360-Rot);
                TimeOfMissileLaunch = time(nullptr);
            }
    }
    void Enemy::ShieldAction()
    {
        if (RECHARGINGSHIELDS)
        {
            if (HP == 1 and time(nullptr) - ShieldRechargeTimer > ShieldRechargeTime)
                HP = 2;
        }
    }
    void Enemy::NextWave()
    {
        if (!ISALIVE)
        {
            Intermision = true;
            if (time(nullptr) - TimeOfDeath > IntermissionTime)
            {
                Intermision = false;
                SpawnProtocol();
            }
        }
    }
    bool Enemy::FetchIntermission()
    {
        return Intermision;
    }



    //AAR
    int Enemy::AAR_CurrentKills()
    {
        return CurrentKills;
    }