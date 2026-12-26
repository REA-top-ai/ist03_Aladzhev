#include "Game.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <fstream>

Game::Game()
    : window(sf::VideoMode(cfg::WINDOW_W, cfg::WINDOW_H),
             "Neon Snake",
             sf::Style::Titlebar | sf::Style::Close)
{
    window.setFramerateLimit(60);
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    fontLoaded = loadFont(font);

    if (fontLoaded) {
        scoreText.setFont(font);
        scoreText.setCharacterSize(22);
        scoreText.setFillColor(cfg::TEXT_COLOR);
        scoreText.setPosition(15.0f, 12.0f);

        highScoreText.setFont(font);
        highScoreText.setCharacterSize(22);
        highScoreText.setFillColor(cfg::TEXT_COLOR);
    }

    loadHighScore();
    food.spawn(snake.body());
    updateScoreText();
}

bool Game::loadFont(sf::Font& f) {
    const std::vector<std::string> paths = {
        "resources/font.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/consola.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf",
        "/System/Library/Fonts/Supplemental/Courier New.ttf"
    };
    for (const auto& p : paths) {
        if (f.loadFromFile(p)) return true;
    }
    return false;
}

void Game::loadHighScore() {
    std::ifstream f("highscore.txt");
    if (f) f >> highScore;
    if (highScore < 0) highScore = 0;
}

void Game::saveHighScore() {
    std::ofstream f("highscore.txt");
    f << highScore;
}

void Game::updateScoreText() {
    if (fontLoaded) {
        scoreText.setString("SCORE: " + std::to_string(score));
        highScoreText.setString("BEST: " + std::to_string(highScore));
        auto b = highScoreText.getLocalBounds();
        highScoreText.setPosition(cfg::WINDOW_W - b.width - 20.0f, 12.0f);
    }
    window.setTitle("Neon Snake  -  Score: " + std::to_string(score)
                    + "  |  Best: " + std::to_string(highScore));
}

void Game::run() {
    sf::Clock clock;
    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        if (dt > 0.1f) dt = 0.1f;

        processEvents();
        update(dt);
        render();
    }
}

void Game::processEvents() {
    sf::Event e;
    while (window.pollEvent(e)) {
        if (e.type == sf::Event::Closed) {
            window.close();
        } else if (e.type == sf::Event::KeyPressed) {
            handleInput(e.key.code);
        }
    }
}

void Game::handleInput(sf::Keyboard::Key key) {
    if (key == sf::Keyboard::Escape) {
        window.close();
        return;
    }

    if (gameOver) {
        if (key == sf::Keyboard::R) restart();
        return;
    }

    if (key == sf::Keyboard::P) {
        paused = !paused;
        return;
    }

    switch (key) {
        case sf::Keyboard::Up:    case sf::Keyboard::W: snake.setDir(Dir::Up);    break;
        case sf::Keyboard::Down:  case sf::Keyboard::S: snake.setDir(Dir::Down);  break;
        case sf::Keyboard::Left:  case sf::Keyboard::A: snake.setDir(Dir::Left);  break;
        case sf::Keyboard::Right: case sf::Keyboard::D: snake.setDir(Dir::Right); break;
        default: break;
    }
}

void Game::update(float dt) {
    animTime += dt;

    if (gameOver) {
        updateParticles(dt);
        return;
    }
    if (paused) {
        return;
    }

    snake.update(dt);

    if (snake.head() == food.pos()) {
        score += 10;
        snake.grow();
        spawnParticles(food.pos());
        food.spawn(snake.body());

        if (score > highScore) {
            highScore = score;
            saveHighScore();
        }
        updateScoreText();
    }

    if (snake.collides()) {
        gameOver = true;
    }

    updateParticles(dt);
}

void Game::updateParticles(float dt) {
    for (auto& p : particles) p.update(dt);
    particles.erase(
        std::remove_if(particles.begin(), particles.end(),
                       [](const Particle& p) { return !p.alive(); }),
        particles.end());
}

void Game::spawnParticles(sf::Vector2i gridPos) {
    const sf::Vector2f center(
        gridPos.x * (float)cfg::CELL + cfg::CELL * 0.5f,
        gridPos.y * (float)cfg::CELL + cfg::TOP_BAR + cfg::CELL * 0.5f);

    for (int i = 0; i < 26; ++i) {
        Particle p;
        p.pos = center;

        float angle = (std::rand() % 360) * 3.14159f / 180.0f;
        float speed = 80.0f + (std::rand() % 140);

        p.vel     = { std::cos(angle) * speed, std::sin(angle) * speed };
        p.maxLife = 0.55f + (std::rand() % 40) / 100.0f;
        p.life    = p.maxLife;
        p.color   = cfg::FOOD_COLOR;
        p.size    = 2.0f + (std::rand() % 3);

        particles.push_back(p);
    }
}

void Game::restart() {
    snake.reset();
    particles.clear();
    score     = 0;
    gameOver  = false;
    paused    = false;
    animTime  = 0.0f;

    food.spawn(snake.body());
    updateScoreText();
}

void Game::render() {
    window.clear(cfg::BG_COLOR);

    drawGrid();
    food.draw(window, animTime);
    snake.draw(window);

    for (const auto& p : particles) p.draw(window);

    drawTopBar();

    if (gameOver) drawGameOver();

    window.display();
}

void Game::drawGrid() {
    sf::RectangleShape line;
    line.setFillColor(cfg::GRID_COLOR);

    for (int x = 0; x <= cfg::GRID_W; ++x) {
        line.setSize({ 1.0f, (float)(cfg::GRID_H * cfg::CELL) });
        line.setPosition((float)(x * cfg::CELL), (float)cfg::TOP_BAR);
        window.draw(line);
    }
    for (int y = 0; y <= cfg::GRID_H; ++y) {
        line.setSize({ (float)(cfg::GRID_W * cfg::CELL), 1.0f });
        line.setPosition(0.0f, (float)(cfg::TOP_BAR + y * cfg::CELL));
        window.draw(line);
    }
}

void Game::drawTopBar() {
    sf::RectangleShape bar({ (float)cfg::WINDOW_W, (float)cfg::TOP_BAR });
    bar.setFillColor(cfg::TOPBAR_COLOR);
    window.draw(bar);

    if (fontLoaded) {
        window.draw(scoreText);
        window.draw(highScoreText);
    }
}

void Game::drawGameOver() {
    sf::RectangleShape overlay({ (float)cfg::WINDOW_W,
                                 (float)(cfg::WINDOW_H - cfg::TOP_BAR) });
    overlay.setFillColor(sf::Color(0, 0, 0, 160));
    overlay.setPosition(0.0f, (float)cfg::TOP_BAR);
    window.draw(overlay);

    if (!fontLoaded) return;

    sf::Text go("GAME OVER", font, 52);
    go.setFillColor(cfg::FOOD_COLOR);
    auto b = go.getLocalBounds();
    go.setPosition((cfg::WINDOW_W - b.width) * 0.5f,
                   cfg::TOP_BAR + 130.0f);
    window.draw(go);

    sf::Text hint("Press R to restart", font, 24);
    hint.setFillColor(cfg::TEXT_COLOR);
    b = hint.getLocalBounds();
    hint.setPosition((cfg::WINDOW_W - b.width) * 0.5f,
                     cfg::TOP_BAR + 220.0f);
    window.draw(hint);

    sf::Text hint2("ESC to quit", font, 18);
    hint2.setFillColor(cfg::TEXT_COLOR);
    b = hint2.getLocalBounds();
    hint2.setPosition((cfg::WINDOW_W - b.width) * 0.5f,
                      cfg::TOP_BAR + 260.0f);
    window.draw(hint2);
}