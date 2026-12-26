#pragma once
#include <SFML/Graphics.hpp>
#include <deque>
#include "Config.hpp"

enum class Dir { Up, Down, Left, Right };

class Snake {
public:
    Snake();

    void reset();
    void setDir(Dir d);
    void update(float dt);
    void grow();
    bool collides() const;

    const std::deque<sf::Vector2i>& body() const { return segments; }
    sf::Vector2i head() const { return segments.front(); }

    void draw(sf::RenderTarget& rt) const;

private:
    std::deque<sf::Vector2i> segments;
    Dir   dir;
    Dir   pendingDir;
    float timer = 0.0f;
    float step  = cfg::BASE_STEP;
    bool  growing = false;
};