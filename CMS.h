#pragma once
#include "Biblioteki.h"
class CMS
{
private:
    float DeathMultiply = 2.0f;
    float MaxLifeTime = 2.0f;

    std::shared_ptr<sf::Texture> CMSTexture;
    sf::Sprite CMSSprite;
    float PosX, PosY;

    time_t SpawnTime;
public:
    CMS()
    {
        CMSTexture = std::make_shared<sf::Texture>();
        CMSTexture->loadFromFile("./RES/CMS.png");
        CMSSprite.setTexture(*CMSTexture);
        CMSSprite.setOrigin(CMSTexture->getSize().x / 2, CMSTexture->getSize().y / 2);
    }
    void SelfUpdate();
    void Deploy(float X, float Y);
    void render(sf::RenderTarget& window);
};