#pragma once
#include <SFML/Graphics.hpp>
#include <deque>
#include "Config.hpp"

class Food {
public:
    Food() = default;

    void spawn(const std::deque<sf::Vector2i>& avoid);
    sf::Vector2i pos() const { return position; }

    void draw(sf::RenderTarget& rt, float time) const;

private:
    sf::Vector2i position { 0, 0 };
};