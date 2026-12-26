# 🐍 Neon Snake (C++ / SFML)

Неоновая змейка с частицами, рекордом и плавными эффектами.

## Управление
- **Стрелки** или **WASD** — движение
- **P** — пауза
- **R** — рестарт (после Game Over)
- **ESC** — выход

## Сборка

### Linux (Ubuntu/Debian)
```bash
sudo apt install g++ cmake libsfml-dev
mkdir build && cd build
cmake ..
make -j
./NeonSnake
