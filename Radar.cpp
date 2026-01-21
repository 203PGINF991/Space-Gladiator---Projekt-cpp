#include "Biblioteki.h"
#include "Radar.h"

void Radar::CreateNewGame()
{
    RadarOpenTexture.loadFromFile("./RES/OpenSeeker.png");
    RadarClosedTexture.loadFromFile("./RES/ClosedSeeker.png");
    RadarSprite.setTexture(RadarOpenTexture);
    RadarSprite.setOrigin(RadarSprite.getTextureRect().width / 2, RadarSprite.getTextureRect().height / 2);

    PosX = ScreenWidth / 2;
    PosY = ScreenHeight / 2;

    Locked = false;
    TargetLocked = false;
}
void Radar::render(sf::RenderTarget& target, Enemy& tgt, Player& usr)
{
    if (usr.FetchIsAlive())
    {
        TargetLocked = tgt.IsTracked();
        if (TargetLocked)
        {
            RadarSprite.setTexture(RadarClosedTexture);
            RadarSprite.setPosition(tgt.getX(), tgt.getY());
        }
        else
        {
            RadarSprite.setTexture(RadarOpenTexture);
            RadarSprite.setPosition(PosX, PosY);
        }
        target.draw(RadarSprite);
    }
}
void Radar::AttemptLock(Enemy& tgt, Player& rec)
{
    if (!TargetLocked and tgt.IsAlive())
    {
        if ((PosX > tgt.getX() - tgt.getSize()) and (PosX < tgt.getX() + tgt.getSize()))
        {
            if ((PosY > tgt.getY() - tgt.getSize()) and (PosY < tgt.getY() + tgt.getSize()))
            {
                TargetLocked = true;
                tgt.OverrideTargetLock(TargetLocked);
                LockTime = time(nullptr);
            }
        }
    }
}
void Radar::UpdateLockTime(Enemy& tgt, Player& rec)
{
    if (!tgt.IsAlive() or !rec.FetchIsAlive())
    {
        TargetLocked = false;
        tgt.OverrideTargetLock(TargetLocked);
        return;
    }
    if (time(nullptr) - LockTime > LockOnTime and TargetLocked)
    {
        TargetLocked = false;
        tgt.OverrideTargetLock(TargetLocked);
        PosX = tgt.getX();
        PosY = tgt.getY();
    }
}
void Radar::MoveLeft()
{
    PosX = PosX - SpeedConstant;
    ForceFixPosition();
}
void Radar::MoveRight()
{
    PosX = PosX + SpeedConstant;
    ForceFixPosition();
}
void Radar::MoveUp()
{
    PosY = PosY - SpeedConstant;
    ForceFixPosition();
}
void Radar::MoveDown()
{
    PosY = PosY + SpeedConstant;
    ForceFixPosition();
}
void Radar::ForceFixPosition()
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
bool Radar::FetchTargetLock()
{
    return TargetLocked;
}