#include "Snake.hpp"
#include "Render.hpp"
#include <algorithm>

Snake::Snake() { reset(); }

void Snake::reset() {
    segments.clear();
    const int cx = cfg::GRID_W / 2;
    const int cy = cfg::GRID_H / 2;

    segments.push_back({cx,     cy});
    segments.push_back({cx - 1, cy});
    segments.push_back({cx - 2, cy});

    dir        = Dir::Right;
    pendingDir = Dir::Right;
    timer      = 0.0f;
    step       = cfg::BASE_STEP;
    growing    = false;
}

void Snake::setDir(Dir d) {
    // защита от разворота на 180° относительно текущего направления
    if (d == Dir::Up    && dir == Dir::Down)  return;
    if (d == Dir::Down  && dir == Dir::Up)    return;
    if (d == Dir::Left  && dir == Dir::Right) return;
    if (d == Dir::Right && dir == Dir::Left)  return;
    pendingDir = d;
}

void Snake::grow() {
    growing = true;
    step = std::max(cfg::MIN_STEP, step - cfg::STEP_DEC);
}

void Snake::update(float dt) {
    timer += dt;
    if (timer < step) return;
    timer -= step;

    dir = pendingDir;

    sf::Vector2i nh = segments.front();
    switch (dir) {
        case Dir::Up:    nh.y -= 1; break;
        case Dir::Down:  nh.y += 1; break;
        case Dir::Left:  nh.x -= 1; break;
        case Dir::Right: nh.x += 1; break;
    }

    segments.push_front(nh);
    if (growing) {
        growing = false;
    } else {
        segments.pop_back();
    }
}

bool Snake::collides() const {
    const sf::Vector2i h = segments.front();

    if (h.x < 0 || h.y < 0 ||
        h.x >= cfg::GRID_W || h.y >= cfg::GRID_H)
        return true;

    for (size_t i = 1; i < segments.size(); ++i) {
        if (segments[i] == h) return true;
    }
    return false;
}

void Snake::draw(sf::RenderTarget& rt) const {
    for (size_t i = 0; i < segments.size(); ++i) {
        sf::Vector2f pos(segments[i].x * (float)cfg::CELL,
                         segments[i].y * (float)cfg::CELL + cfg::TOP_BAR);
        sf::Vector2f size((float)cfg::CELL, (float)cfg::CELL);

        sf::Color color = (i == 0) ? cfg::SNAKE_HEAD : cfg::SNAKE_COLOR;
        drawNeonCell(rt, pos, size, color);
    }
}