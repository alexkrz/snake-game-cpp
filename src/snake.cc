#include <snake/snake.hh>


Snake::Snake() {
    snakeBody.push_back(Position(Screen::GRID_WIDTH / 2, Screen::GRID_HEIGHT / 2));
    dir = NONE;
    growing = false;
}


void Snake::setDirection(const Direction newDir) {
    if ((dir == UP && newDir == DOWN) || (dir == RIGHT && newDir == LEFT) || (dir == DOWN && newDir == UP) || (dir == LEFT && newDir == RIGHT)) return;

    dir = newDir;
}


void Snake::update() {
    Position head = snakeBody[0];

    switch (dir) {
        case UP:
            head.y--;
            break;
        case RIGHT:
            head.x++;
            break;
        case DOWN:
            head.y++;
            break;
        case LEFT:
            head.x--;
            break;
        case NONE:
            return;
    }

    snakeBody.insert(snakeBody.begin(), head);

    if (growing) {
        growing = false;
        return;
    }

    snakeBody.pop_back();
}


bool Snake::checkCollision() {
    const Position& head = snakeBody[0];

    if (!head.isValid()) return true;

    for (size_t i = 1; i < snakeBody.size(); i++) {
        if (head == snakeBody[i]) return true;
    }

    return false;
}


bool Snake::checkFood(const Position& food) { return snakeBody[0] == food; }


void Snake::grow() { growing = true; }


const std::vector<Position>& Snake::getBody() const { return snakeBody; }


Food::Food() : rng(std::random_device{}()), xDist(1, Screen::GRID_WIDTH - 2), yDist(1, Screen::GRID_HEIGHT - 2) { spawn(); }


void Food::spawn() {
    pos.x = xDist(rng);
    pos.y = yDist(rng);
}


void Food::respawn(const Snake& snake) {
    do { spawn(); } while (isOnSnake(snake));
}


bool Food::isOnSnake(const Snake& snake) {
    for (const auto& segment : snake.getBody()) {
        if (pos == segment) return true;
    }

    return false;
}


Position Food::getPosition() const { return pos; }


Game::Game() : window(nullptr), renderer(nullptr), score(0), gameOver(false), paused(false), running(true), lastUpdate(0) {
    if (!init()) { running = false; }
}


Game::~Game() { cleanup(); }


bool Game::init() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL initialisation failed: %s", SDL_GetError());
        return false;
    }

    window = SDL_CreateWindow("Snake Game", Screen::WINDOW_WIDTH, Screen::WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE);
    if (!window) {
        SDL_Log("Window creation failed: %s", SDL_GetError());
        cleanup();
        return false;
    }

    renderer = SDL_CreateRenderer(window, nullptr);
    if (!renderer) {
        SDL_Log("Renderer creation failed: %s", SDL_GetError());
        cleanup();
        return false;
    }

    if (!SDL_SetRenderLogicalPresentation(renderer, Screen::LOGICAL_WIDTH, Screen::LOGICAL_HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX)) {
        SDL_Log("Failed to set logical size: %s", SDL_GetError());
        cleanup();
        return false;
    }

    lastUpdate = SDL_GetTicks();
    return true;
}


void Game::cleanup() {
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
    SDL_Quit();
}


void Game::handleInput() {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        switch (e.type) {
            case SDL_EVENT_QUIT:
                running = false;
                break;
            case SDL_EVENT_KEY_DOWN:
                switch (e.key.scancode) {
                    case SDL_SCANCODE_R:
                        SDL_Log("Restart!\n");
                        restart();
                        break;
                    case SDL_SCANCODE_ESCAPE:
                        running = false;
                        break;
                    case SDL_SCANCODE_SPACE:
                        paused = !paused;
                        break;
                    case SDL_SCANCODE_W:
                    case SDL_SCANCODE_UP:
                        nextDirection = UP;
                        break;
                    case SDL_SCANCODE_A:
                    case SDL_SCANCODE_LEFT:
                        nextDirection = LEFT;
                        break;
                    case SDL_SCANCODE_S:
                    case SDL_SCANCODE_DOWN:
                        nextDirection = DOWN;
                        break;
                    case SDL_SCANCODE_D:
                    case SDL_SCANCODE_RIGHT:
                        nextDirection = RIGHT;
                        break;
                    default:
                        break;
                }
        }
    }
}


void Game::update() {
    if (gameOver || paused) return;

    Uint64 currentTime = SDL_GetTicks();

    if (currentTime - lastUpdate > GameConfig::FRAME_DURATION) {
        if (nextDirection != NONE) {
            snake.setDirection(nextDirection);
            nextDirection = NONE;
        }
		
        snake.update();

        if (snake.checkCollision()) {
            gameOver = true;
            return;
        }

        if (snake.checkFood(food.getPosition())) {
            snake.grow();
            food.respawn(snake);
            score += 1;
        }
		
        lastUpdate = currentTime;
    }
}


void Game::render() {
    setRenderDrawColour(renderer, Colours::BACKGROUND);
//    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

//    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    setRenderDrawColour(renderer, Colours::BORDER);
    
    SDL_RenderFillRect(renderer, &Screen::TOP_BORDER);
    SDL_RenderFillRect(renderer, &Screen::LEFT_BORDER);
    SDL_RenderFillRect(renderer, &Screen::BOTTOM_BORDER);
    SDL_RenderFillRect(renderer, &Screen::RIGHT_BORDER);

    const auto& snakeBody = snake.getBody();
    for (size_t i = 0; i < snakeBody.size(); i++) {
        SDL_FRect rect = {
            static_cast<float>(snakeBody[i].x * Screen::GRID_SIZE + 1),
            static_cast<float>(snakeBody[i].y * Screen::GRID_SIZE + 1),
            static_cast<float>(Screen::GRID_SIZE - 2),
            static_cast<float>(Screen::GRID_SIZE - 2)
        };

        setRenderDrawColour(renderer, (i == 0) ? Colours::SNAKE_HEAD : Colours::SNAKE_BODY);

        if (gameOver) {
            setRenderDrawColour(renderer, Colours::SNAKE_GAMEOVER);
        }
        SDL_RenderFillRect(renderer, &rect);
    }

    SDL_FRect foodRect = {
        static_cast<float>(food.getPosition().x * Screen::GRID_SIZE + 1),
        static_cast<float>(food.getPosition().y * Screen::GRID_SIZE + 1),
        static_cast<float>(Screen::GRID_SIZE - 2),
        static_cast<float>(Screen::GRID_SIZE - 2)
    };

    setRenderDrawColour(renderer, Colours::FOOD);
    SDL_RenderFillRect(renderer, &foodRect);

    SDL_RenderPresent(renderer);
}


void Game::restart() {
    snake = Snake();
    food = Food();
    score = 0;
    gameOver = false;
    lastUpdate = SDL_GetTicks();
}


void Game::run() {
    while (running) {
        handleInput();
        update();
        render();
    }
}


bool Game::isRunning() const { return running; }
