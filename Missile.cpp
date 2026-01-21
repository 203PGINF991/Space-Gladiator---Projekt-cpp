#pragma once
#include "Biblioteki.h"
#include "Missile.h"
#include "Player.h"
#include "Enemy.h"
    bool PlayerMissile::CheckCollision(Enemy& tgt)
    {
        float X = tgt.getX();
        float Y = tgt.getY();
        float S = tgt.getSize();
        if (active)
        {
            if (PosX > (X - S / 2) and (PosX < (X + S / 2)))
                if ((PosY > (Y - S / 2)) and (PosY < (Y + S / 2)))
                {
                    return true;
                }
        }
        return false;
    }
    void PlayerMissile::Track(Enemy& tgt)
    {
        float dx = tgt.getX() - PosX;
        float dy = tgt.getY() - PosY;
        if (tgt.IsTracked())
            if (fmod(fmod((90.f - atan2(dy, dx) * 180.f / PI), 360.f) - Rot, 360.f) < 180.f)
            {
                RotateRight();
            }
            else
            {
                RotateLeft();
            }
        MoveForward();
        if (CheckCollision(tgt))
        {
            tgt.LowerHP();
            active = false;
        }

    }
    void PlayerMissile::trigger(float X, float Y, float R)
    {
        PosX = X;
        PosY = Y;
        Rot = -R;
        active = true;
        TimeOfLaunch = time(nullptr);
    }
    void PlayerMissile::render(sf::RenderTarget& target, Enemy& tgt)
    {
        if (active)
        {
            if (time(nullptr) - TimeOfLaunch > lifetime)
            {
                Detonate(target, tgt);
            }
            else
            {
                MissileSprite.setRotation(-Rot);
                MissileSprite.setPosition(PosX, PosY);
                target.draw(MissileSprite);
                Track(tgt);
            }

        }
    }
    void PlayerMissile::Detonate(sf::RenderTarget& target, Enemy& tgt)
    {
        Explosion.Deploy(PosX, PosY);
        Explosion.render(target);
        PosX = 0; PosY = 0; active = false;
    }
    void PlayerMissile::RotateLeft()
    {
        Rot = Rot + (RotationConstant);
        Rot = fmod(Rot, 360.f);

    }
    void PlayerMissile::RotateRight()
    {
        Rot = Rot - (RotationConstant);
        Rot = fmod(Rot, 360.f);
    }
    void PlayerMissile::MoveForward()
    {
        PosX = PosX + SpeedConstant * sin(-Rot * (PI / 180));
        PosY = PosY - SpeedConstant * cos(-Rot * (PI / 180));
        ForceFixPosition();
    }
    void PlayerMissile::MoveBackwards()
    {
        PosX = PosX - 0.5 * SpeedConstant * sin(-Rot * (PI / 180));
        PosY = PosY + 0.5 * SpeedConstant * cos(-Rot * (PI / 180));
        ForceFixPosition();
    }
    void PlayerMissile::ForceFixPosition()
    {
        if (PosX > ScreenWidth - ((ScreenWidth - GameWidth) / 2))
            active = false;
        if (PosX < (ScreenWidth - GameWidth) / 2)
            active = false;
        if (PosY < 0)
            active = false;
        if (PosY > GameHeight)
            active = false;
    }
    bool PlayerMissile::FetchActive()
    {
        return active;
    }


//#######################################
// ENEMY MISSILE
//#######################################
    bool EnemyMissile::CheckCollision(Player& tgt)
    {
        float X = tgt.getX();
        float Y = tgt.getY();
        float S = tgt.getSize();
        if (active)
        {
            if (PosX > (X - S / 2) and (PosX < (X + S / 2)))
                if ((PosY > (Y - S / 2)) and (PosY < (Y + S / 2)))
                {
                    return true;
                }
        }
        return false;
    }
    void EnemyMissile::Track(Player& tgt)
    {
        float dx = tgt.getX() - PosX;
        float dy = tgt.getY() - PosY;
        if (tgt.IsTracked())
            if (fmod(fmod((90.f - atan2(dy, dx) * 180.f / PI), 360.f) - Rot, 360.f) < 180.f)
            {
                RotateRight();
            }
            else
            {
                RotateLeft();
            }
        MoveForward();
        if (CheckCollision(tgt))
        {
            tgt.LowerHP();
            active = false;
        }

    }
    void EnemyMissile::trigger(float X, float Y, float R)
    {
        PosX = X;
        PosY = Y;
        Rot = -R;
        active = true;
        TimeOfLaunch = time(nullptr);
    }
    void EnemyMissile::render(sf::RenderTarget& target, Player& tgt)
    {
        if (active)
        {
            if (time(nullptr) - TimeOfLaunch > lifetime)
            {
                Detonate(target, tgt);
            }
            else
            {
                MissileSprite.setRotation(-Rot);
                MissileSprite.setPosition(PosX, PosY);
                target.draw(MissileSprite);
                Track(tgt);
            }

        }
    }
    void EnemyMissile::Detonate(sf::RenderTarget& target, Player& tgt)
    {
        Explosion.Deploy(PosX, PosY);
        Explosion.render(target);
        PosX = 0; PosY = 0; active = false;
    }
    void EnemyMissile::RotateLeft()
    {
        Rot = Rot + (RotationConstant);
        Rot = fmod(Rot, 360.f);

    }
    void EnemyMissile::RotateRight()
    {
        Rot = Rot - (RotationConstant);
        Rot = fmod(Rot, 360.f);
    }
    void EnemyMissile::MoveForward()
    {
        PosX = PosX + SpeedConstant * sin(-Rot * (PI / 180));
        PosY = PosY - SpeedConstant * cos(-Rot * (PI / 180));
        ForceFixPosition();
    }
    void EnemyMissile::MoveBackwards()
    {
        PosX = PosX - 0.5 * SpeedConstant * sin(-Rot * (PI / 180));
        PosY = PosY + 0.5 * SpeedConstant * cos(-Rot * (PI / 180));
        ForceFixPosition();
    }
    void EnemyMissile::ForceFixPosition()
    {
        if (PosX > ScreenWidth - ((ScreenWidth - GameWidth) / 2))
            active = false;
        if (PosX < (ScreenWidth - GameWidth) / 2)
            active = false;
        if (PosY < 0)
            active = false;
        if (PosY > GameHeight)
            active = false;
    }
    bool EnemyMissile::FetchActive()
    {
        return active;
    }
    void EnemyMissile::OverrideActive(bool newValue)
    {
        active = newValue;
    }