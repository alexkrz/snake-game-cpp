#include <SDL3/SDL.h>
#include <vector>
#include <random>


namespace GameConfig {
    constexpr int WINDOW_WIDTH = 800;
    constexpr int WINDOW_HEIGHT = 600;
    constexpr int LOGICAL_WIDTH = 800;
    constexpr int LOGICAL_HEIGHT = 600;
    constexpr int GRID_SIZE = 20;
    constexpr int GRID_WIDTH = LOGICAL_WIDTH / GRID_SIZE;
    constexpr int GRID_HEIGHT = LOGICAL_HEIGHT / GRID_SIZE;
    constexpr Uint64 FRAME_DURATION  = 150;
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
        return x >= 0 && x < GameConfig::GRID_WIDTH && y >= 0 && y < GameConfig::GRID_HEIGHT;
    }
};


class Snake {
    private:
        std::vector<Position> snakeBody;
        Direction dir;
        bool growing;
    
    public:
        Snake();
        void setDirection(Direction newDir);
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
