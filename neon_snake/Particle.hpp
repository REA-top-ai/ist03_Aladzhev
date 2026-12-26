#pragma once
#include <SFML/Graphics.hpp>

struct Particle {
    sf::Vector2f pos;
    sf::Vector2f vel;
    float life    = 0.0f;
    float maxLife = 1.0f;
    sf::Color color;
    float size    = 3.0f;

    void update(float dt) {
        pos += vel * dt;
        vel *= (1.0f - 2.5f * dt);   // трение
        life -= dt;
    }

    bool alive() const { return life > 0.0f; }

    void draw(sf::RenderTarget& rt) const {
        float t = life / maxLife;
        if (t < 0.0f) t = 0.0f;

        // свечение
        sf::CircleShape glow(size * 3.0f);
        glow.setOrigin(size * 3.0f, size * 3.0f);
        glow.setPosition(pos);
        glow.setFillColor(sf::Color(color.r, color.g, color.b,
                                    static_cast<sf::Uint8>(60 * t)));
        rt.draw(glow);

        // ядро
        sf::CircleShape core(size);
        core.setOrigin(size, size);
        core.setPosition(pos);
        core.setFillColor(sf::Color(color.r, color.g, color.b,
                                    static_cast<sf::Uint8>(255 * t)));
        rt.draw(core);
    }
};