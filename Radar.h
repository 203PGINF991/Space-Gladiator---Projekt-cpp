#pragma once
#include "Biblioteki.h"
#include "Enemy.h"
#include "Player.h"
class Radar
{
    private:
        int SpeedConstant = 5;
        float LockOnTime = 5; //sekundy
        //---------------------
        sf::Texture RadarOpenTexture;
        sf::Texture RadarClosedTexture;
        sf::Sprite RadarSprite;

        float PosX, PosY;

        bool Locked;
        bool TargetLocked;
        time_t LockTime;
    public:
        Radar()
        {
            CreateNewGame();
        }
        void CreateNewGame();
        void render(sf::RenderTarget& target, Enemy& tgt, Player& usr);
        void AttemptLock(Enemy& tgt, Player& rec);
        void UpdateLockTime(Enemy& tgt, Player& rec);
        void MoveLeft();
        void MoveRight();
        void MoveUp();
        void MoveDown();
        void ForceFixPosition();
        bool FetchTargetLock();
};