#include "Food.hpp"
#include <cstdlib>
#include <cmath>
#include <vector>

void Food::spawn(const std::deque<sf::Vector2i>& avoid) {
    std::vector<sf::Vector2i> freeCells;
    freeCells.reserve(cfg::GRID_W * cfg::GRID_H);

    for (int y = 0; y < cfg::GRID_H; ++y) {
        for (int x = 0; x < cfg::GRID_W; ++x) {
            sf::Vector2i p(x, y);
            bool taken = false;
            for (const auto& s : avoid) {
                if (s == p) { taken = true; break; }
            }
            if (!taken) freeCells.push_back(p);
        }
    }

    if (freeCells.empty()) return;
    position = freeCells[std::rand() % freeCells.size()];
}

void Food::draw(sf::RenderTarget& rt, float time) const {
    const sf::Vector2f pos(position.x * (float)cfg::CELL,
                           position.y * (float)cfg::CELL + cfg::TOP_BAR);
    const float half = cfg::CELL * 0.5f;
    const sf::Vector2f center(pos.x + half, pos.y + half);

    // пульсация
    const float pulse = 0.5f + 0.5f * std::sin(time * 5.0f);

    // свечение
    for (int i = 5; i >= 1; --i) {
        float radius = half + i * 2.5f + pulse * 3.0f;
        sf::CircleShape glow(radius);
        glow.setOrigin(radius, radius);
        glow.setPosition(center);
        sf::Color c = cfg::FOOD_COLOR;
        c.a = static_cast<sf::Uint8>(18 + 10 * pulse + 12 / i);
        glow.setFillColor(c);
        rt.draw(glow);
    }

    // ядро
    sf::CircleShape core(half - 5.0f);
    core.setOrigin(half - 5.0f, half - 5.0f);
    core.setPosition(center);
    core.setFillColor(cfg::FOOD_COLOR);
    rt.draw(core);
}