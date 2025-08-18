[![C++](https://img.shields.io/badge/C%2B%2B-23-blue.svg)](https://en.cppreference.com/w/cpp/23)
[![SDL3](https://img.shields.io/badge/SDL3-3.0-blue.svg)](https://www.libsdl.org/)
[![License](https://img.shields.io/github/license/giansimone/snake-game-cpp)](https://github.com/giansimone/snake-game-cpp/blob/main/LICENSE)

# A Snake Game in C++ (SDL3)

![Example Screenshot](assets/snake-game-screenshot.png)

## Overview

This is a simple snake game implemented in C++ using the SDL3 library. The game allows players to control a snake that grows longer as it eats food, with the objective of avoiding collisions with itself and the walls. The game features basic graphics, providing a nostalgic experience reminiscent of classic arcade games.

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
- Press `P` to pause and resume the game.

## Gameplay

- The snake starts with a length of 1 and grows by 1 unit each time it eats food.
- The game ends when the snake collides with itself or the walls.


## Contributing
Contributions are welcome! If you have suggestions for improvements or new features, feel free to open an issue or submit a pull request.

## License
This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.