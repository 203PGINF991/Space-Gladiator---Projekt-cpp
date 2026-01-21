#pragma once
#include "Biblioteki.h"
#include "CMS.h"

    void CMS::SelfUpdate()
    {

        CMSSprite.rotate(rand() % 20-2);

        float elapsed = static_cast<float>(time(nullptr) - SpawnTime);

        float alphaFactor = 1.0f - (elapsed / MaxLifeTime);
        if (alphaFactor < 0.0f) alphaFactor = 0.0f;

        CMSSprite.setColor(sf::Color(255, 255, 255, static_cast<sf::Uint8>(255 * alphaFactor)));
    }
    void CMS::Deploy(float X, float Y)
    {
        SpawnTime = time(nullptr);
        CMSSprite.setPosition(sf::Vector2f(X,Y));
    }
    void CMS::render(sf::RenderTarget& window) {
        window.draw(CMSSprite);
    }