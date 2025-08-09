#pragma once

#include <SDL3/SDL.h>
#include <vector>
#include <map>
#include <random>


namespace GameConfig {
    constexpr Uint32 FRAME_RATE = 8;
    constexpr float FIXED_DT = 1.0f / static_cast<float>(FRAME_RATE);
}


namespace Colours {
    constexpr SDL_Color BACKGROUND = {0, 0, 0, SDL_ALPHA_OPAQUE};
    constexpr SDL_Color BORDER = {255, 255, 255, SDL_ALPHA_OPAQUE};
    constexpr SDL_Color FOOD = {255, 0, 0, SDL_ALPHA_OPAQUE};
    constexpr SDL_Color SNAKE_HEAD = {0, 255, 0, SDL_ALPHA_OPAQUE};
    constexpr SDL_Color SNAKE_BODY = {0, 155, 0, SDL_ALPHA_OPAQUE};
    constexpr SDL_Color SNAKE_GAMEOVER = {155, 155, 155, SDL_ALPHA_OPAQUE};
}


inline void setRenderDrawColour(SDL_Renderer* renderer, const SDL_Color& colour) {
    SDL_SetRenderDrawColor(renderer, colour.r, colour.g, colour.b, colour.a);
}


namespace Screen {
    constexpr int WINDOW_WIDTH = 800;
    constexpr int WINDOW_HEIGHT = 600;
    constexpr int LOGICAL_WIDTH = WINDOW_WIDTH;
    constexpr int LOGICAL_HEIGHT = WINDOW_HEIGHT;
    constexpr int GRID_SIZE = 20;
    constexpr int GRID_WIDTH = LOGICAL_WIDTH / GRID_SIZE - 2;
    constexpr int GRID_HEIGHT = LOGICAL_HEIGHT / GRID_SIZE - 2;
    constexpr int BORDER_THICKNESS = GRID_SIZE / 8;
    constexpr int BORDER_OFFSET =  GRID_SIZE - BORDER_THICKNESS;
    constexpr SDL_FRect TOP_BORDER = {
        static_cast<float>(BORDER_OFFSET),
        static_cast<float>(BORDER_OFFSET),
        static_cast<float>(LOGICAL_WIDTH - 2 * BORDER_OFFSET),
        static_cast<float>(BORDER_THICKNESS)
    };
    constexpr SDL_FRect RIGHT_BORDER = {
        static_cast<float>(LOGICAL_WIDTH - GRID_SIZE),
        static_cast<float>(BORDER_OFFSET),
        static_cast<float>(BORDER_THICKNESS),
        static_cast<float>(LOGICAL_HEIGHT - 2 * BORDER_OFFSET)
    };
    constexpr SDL_FRect BOTTOM_BORDER = {
        static_cast<float>(BORDER_OFFSET),
        static_cast<float>(LOGICAL_HEIGHT - GRID_SIZE),
        static_cast<float>(LOGICAL_WIDTH - 2 * BORDER_OFFSET),
        static_cast<float>(BORDER_THICKNESS)
    };
    constexpr SDL_FRect LEFT_BORDER = {
        static_cast<float>(BORDER_OFFSET),
        static_cast<float>(BORDER_OFFSET),
        static_cast<float>(BORDER_THICKNESS),
        static_cast<float>(LOGICAL_HEIGHT - 2 * BORDER_OFFSET)
    };
}


enum Direction { UP, DOWN, LEFT, RIGHT, NONE };


struct Position {
    int x, y;

    Position(int x = 0, int y = 0): x(x), y(y) {}

    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }
    
    Position operator+(const Position& other) const {
        return Position(x + other.x, y + other.y);
    }

    bool isValid() const {
        return x >= 1 && x <= Screen::GRID_WIDTH && y >= 1  && y <= Screen::GRID_HEIGHT;
    }
};


inline const std::map<Direction, Position> directionVectors = {
    {UP, {0, -1}},
    {DOWN, {0, 1}},
    {LEFT, {-1, 0}},
    {RIGHT, {1, 0}},
    {NONE, {0, 0}}
};


class Snake {
    private:
        std::vector<Position> snakeBody;
        Direction dir;
        bool growing;
    
    public:
        Snake();
        void setDirection(const Direction newDir);
        void update();
        bool checkCollision();
        bool checkFood(const Position& food);
        void grow();
        const std::vector<Position>& getBody() const;
};


class Food {
    private:
        Position pos;
        std::mt19937 rng;
        std::uniform_int_distribution<int> xDist;
        std::uniform_int_distribution<int> yDist;

    public:
        Food();
        void spawn();
        void respawn(const Snake& snake);
        bool isOnSnake(const Snake& snake);
        Position getPosition() const;
};


class Game {
    private:
        SDL_Window* window;
        SDL_Renderer* renderer;
        Snake snake;
        Direction nextDirection;
        Food food;
        int score;
        bool gameOver;
        bool paused;
        bool running;
        Uint64 lastUpdate;
        float accumulator;

    public:
        Game(); 
        ~Game();
        bool init();
        void cleanup();
        void handleInput();
        void update();
        void render();
        void restart();
        void run();
        bool isRunning() const;
};
