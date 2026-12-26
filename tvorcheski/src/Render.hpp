#pragma once
#include <SFML/Graphics.hpp>
#include <algorithm>

// Рисует «неоновую» клетку: несколько полупрозрачных слоёв + яркое ядро.
inline void drawNeonCell(sf::RenderTarget& rt,
                         sf::Vector2f pos,
                         sf::Vector2f size,
                         sf::Color color)
{
    for (int i = 3; i >= 1; --i) {
        float spread = i * 2.0f;
        sf::RectangleShape glow({size.x + spread * 2.0f,
                                 size.y + spread * 2.0f});
        glow.setPosition(pos.x - spread, pos.y - spread);
        sf::Color c = color;
        c.a = static_cast<sf::Uint8>(15 + 25 / i);
        glow.setFillColor(c);
        rt.draw(glow);
    }

    const float inset = 3.0f;
    sf::RectangleShape core({size.x - inset * 2.0f,
                             size.y - inset * 2.0f});
    core.setPosition(pos.x + inset, pos.y + inset);
    core.setFillColor(color);
    rt.draw(core);
}