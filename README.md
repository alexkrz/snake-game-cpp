# A Snake Game in C++ (SDL3)

A C++ implementation of the snake game based on SDL3.

## Overview

This project is a simple implementation of the classic snake game using the SDL3 library. The game features basic controls, a growing snake, and food that appears randomly on the screen.

## Features

- Simple and intuitive controls.
- Snake grows longer as it eats food.
- Randomly generated food.
- Game over condition when the snake collides with itself or the walls.
- Score tracking.
- Basic graphics using SDL3.

## Requirements

- C++ compiler (C++23 or later)
- SDL3 library
- CMake (for building the project)
- Git (for cloning the repository)

## Installation

1. Clone the repository:
   ```bash
   git clone https://github.com/giansimone/snake-game-cpp.git
   cd snake-game-cpp
   ```

2. Install SDL3:
    - On Ubuntu:
      ```bash
      sudo apt install libsdl3-dev
      ```
    - On macOS, you can use Homebrew:
      ```bash
      brew install sdl3
      ```
    - On Windows, follow the instructions on the [SDL3 website](https://www.libsdl.org/download-3.0.php) to download and set up SDL3.

3. Build the project using CMake:
   ```bash
   mkdir build
   cd build
   cmake ..
   make
   ```

4. Run the game:
   ```bash
   ./bin/snake
   ```

## Controls

- Arrow keys to move the snake (Up, Down, Left, Right) or WASD keys.
- Press `Esc` to exit the game.
- Press `R` to restart the game after a game over or to reset the game.

## Contributing
Contributions are welcome! If you have suggestions for improvements or new features, feel free to open an issue or submit a pull request.

## License
This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.