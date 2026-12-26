#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

#include "Config.hpp"
#include "Snake.hpp"
#include "Food.hpp"
#include "Particle.hpp"

class Game {
public:
    Game();
    void run();

private:
    void processEvents();
    void handleInput(sf::Keyboard::Key key);
    void update(float dt);
    void render();

    void drawGrid();
    void drawTopBar();
    void drawGameOver();

    void updateParticles(float dt);
    void spawnParticles(sf::Vector2i gridPos);

    void restart();
    void loadHighScore();
    void saveHighScore();
    void updateScoreText();

    bool loadFont(sf::Font& f);

private:
    sf::RenderWindow window;
    sf::Font         font;
    bool             fontLoaded = false;
    sf::Text         scoreText;
    sf::Text         highScoreText;

    Snake                  snake;
    Food                   food;
    std::vector<Particle>  particles;

    int   score     = 0;
    int   highScore = 0;
    bool  gameOver  = false;
    bool  paused    = false;
    float animTime  = 0.0f;
};