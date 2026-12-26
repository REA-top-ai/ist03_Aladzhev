\
#pragma once
#include <SFML/Graphics.hpp>

namespace cfg {
    constexpr int CELL = 24;
    constexpr int GRID_W = 30;
    constexpr int GRID_H = 20;
    constexpr int TOP_BAR = 48;
    constexpr int WINDOW_W = GRID_W * CELL;
    constexpr int WINDOW_H = TOP_BAR + GRID_H * CELL;

    constexpr float BASE_STEP = 0.13f;
    constexpr float MIN_STEP = 0.055f;
    constexpr float STEP_DEC = 0.003f;

    const sf::Color BG_COLOR(7, 10, 22);
    const sf::Color GRID_COLOR(22, 34, 55);
    const sf::Color TOPBAR_COLOR(12, 18, 35);
    const sf::Color TEXT_COLOR(220, 235, 255);
    const sf::Color SNAKE_COLOR(0, 220, 190);
    const sf::Color SNAKE_HEAD(100, 255, 220);
    const sf::Color FOOD_COLOR(255, 65, 125);
}
