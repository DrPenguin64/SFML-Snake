

#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>  // minimum
#include <random>
#include "PlayerBit.h"
#include "Utils.h"


// Data
int gridWidth = 15; // How many tiles
int gridHeight = 10;
int squareSize = 32; // Pixels

int gridBorder = 1; // Pixels
sf::Color gridBorderColor = sf::Color::Black;
sf::Color gridFillColor = sf::Color::White;

// Important references
std::vector<std::vector<sf::RectangleShape>> grid;
sf::RenderWindow window;
sf::CircleShape apple;
sf::Vector2i prevApplePos = { -1,-1 };
sf::Vector2i appleGridPos;

// Holds every grid position
std::vector<sf::Vector2i> allPositions;

// Player related
sf::Vector2i playerPosition;
int snakeLength;
sf::Vector2i moveDirection;
PlayerBit snakeHead;
PlayerBit* ultraTail = nullptr;

sf::Clock moveClock;             // timer
const float MOVE_INTERVAL = 0.2f; // seconds per move (max 5 moves/sec)



// Apple setting
//std::vector applePosition = { -1,-1 };

/* Todo
* Generate grid
* Place apple on random location
*/



void createAllPositions()
{
    allPositions.reserve(gridWidth * gridHeight);

    // Step 1: generate every possible (x, y)
    for (int y = 0; y < gridHeight; ++y) {
        for (int x = 0; x < gridWidth; ++x) {
            allPositions.emplace_back(x, y);
        }
    }
}

void createApple()
{
    apple = sf::CircleShape((float)squareSize/2);
    apple.setFillColor(sf::Color::Green);
}

void createGrid()
{
    // Create 
    grid = std::vector<std::vector<sf::RectangleShape>>(gridHeight, std::vector<sf::RectangleShape>(gridWidth));
    for (int y = 0; y < gridHeight; ++y) {
        for (int x = 0; x < gridWidth; ++x) {
            auto& r = grid[y][x];

            r.setSize({ (float)squareSize, (float)squareSize });
            r.setPosition({ (float)(x * squareSize), (float)(y * squareSize) });
            r.setFillColor(gridBorderColor);
        }
    }

}
// Return in "grid units"
sf::Vector2i getApplePosition()
{
    return { (int)std::floor(apple.getPosition().x / squareSize), (int)std::floor(apple.getPosition().y / squareSize) };
}

void setApplePos(int x, int y)
{
    prevApplePos = getApplePosition();
    apple.setPosition({ (float)x * squareSize, (float)y * squareSize });
}


/// <summary>
/// Returns a random position in grid units that is not in banned.
/// </summary>
sf::Vector2i getRandomApplePosition(const std::vector<sf::Vector2i>& banned) {

    static std::mt19937 gen(std::random_device{}());

    std::vector<sf::Vector2i> valid = allPositions; // copy

    valid.erase(
        std::remove_if(
            valid.begin(),
            valid.end(),
            [&](const sf::Vector2i& p) {
                return std::find(banned.begin(), banned.end(), p) != banned.end();
            }
        ),
        valid.end()
    );

    if (valid.empty())
        throw std::runtime_error("No valid positions");

    std::uniform_int_distribution<size_t> dist(0, valid.size() - 1);
    return valid[dist(gen)];
}

/// <summary>
/// Move apple.position to a valid spot.
/// </summary>
void randomizeApplePosition()
{
    appleGridPos = getRandomApplePosition(std::vector<sf::Vector2i>{playerPosition, prevApplePos});
    
    // Apply the new position to the apple so the change is visible in the window.
    setApplePos(appleGridPos.x, appleGridPos.y);
    std::cout << "Apple placed to " << appleGridPos.x << ", " << appleGridPos.y << "\n";
}

void renderApple()
{
    //std::cout << "apple.getPosition: " << apple.getPosition().x << ", " << apple.getPosition().y << "\n";
    window.draw(apple);
}

void renderGrid()
{
    for (int y = 0; y < gridHeight; ++y) {
        for (int x = 0; x < gridWidth; ++x) {
            auto& r = grid[y][x]; 
            window.draw(r);
            sf::RectangleShape filled = sf::RectangleShape({ (float)(squareSize - gridBorder), (float)(squareSize - gridBorder) });
            filled.setSize({ (float)squareSize, (float)squareSize });
            filled.setPosition({ (float)(x * squareSize + gridBorder), (float)(y * squareSize + gridBorder) });
            filled.setFillColor(gridFillColor);
            window.draw(filled);

        }
    }
}


// Player logic 


PlayerBit* player;


// Core game loopss

void Init()
{
    window = sf::RenderWindow(sf::VideoMode({ (unsigned)gridWidth*squareSize, (unsigned)gridHeight * squareSize }), "SFML Test");
    
    createApple();
    createGrid();
    // Contains every grid position
    createAllPositions();
    
    playerPosition = { 8, 5 };
    snakeHead = new PlayerBit(nullptr, nullptr, playerPosition);
    snakeHead.isHead = true;

    // Set apple position
    randomizeApplePosition();

}

void MainLoop()
{
    // Game logic goes first
    //std::cout << "Dir" << snakeHead.direction.x << ", " << snakeHead.direction.y << "\n";
    // Render shit
    renderGrid();
    renderApple();
    snakeHead.RenderAll();
}


int main()
{
    Init();
   
    while (window.isOpen())
    {
        
        while (const std::optional event = window.pollEvent())
        {
            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (keyPressed->code == sf::Keyboard::Key::Up)
                {
                    std::cout << "Up\n";
                    // Up arrow pressed (once)
                    //snakeHead.setDirection(sf::Vector2i({ 0, -1 }));
                    snakeHead.direction = sf::Vector2i({ 0,-1 });
                    std::cout << "Dir" << snakeHead.direction.x << ", " << snakeHead.direction.y << "\n";
                }
                else if (keyPressed->code == sf::Keyboard::Key::Down)
                {
                    std::cout << "Down\n";
                    // Down arrow pressed
                    //snakeHead.setDirection(sf::Vector2i({ 0, 1 }));
                    snakeHead.direction = sf::Vector2i({ 0,1 });
                }
                else if (keyPressed->code == sf::Keyboard::Key::Left)
                {
                    // Left arrow pressed
                    //snakeHead.setDirection(sf::Vector2i({ -1, 0 }));
                    snakeHead.direction = sf::Vector2i({ -1,0 });
                }
                else if (keyPressed->code == sf::Keyboard::Key::Right)
                {
                    // Right arrow pressed
                    //snakeHead.setDirection(sf::Vector2i({ 1, 0 }));
                    snakeHead.direction = sf::Vector2i({ 1,0 });
                }
                
            }

        }
        sf::Time elapsed = moveClock.getElapsedTime();
        if (elapsed.asSeconds() >= MOVE_INTERVAL)
        {
            moveClock.restart();  // reset timer

            // Call your movement method here
            // e.g., snake.move(snakeDirection);
            snakeHead.Move(snakeHead.direction.x, snakeHead.direction.y);

            // SPECIAL COLLISION EVENTS
            int appleGridX = appleGridPos.x;
            int appleGridY = appleGridPos.y;
            if (snakeHead.gridPosition.x == appleGridX && snakeHead.gridPosition.y == appleGridY)
            {
                // Eat apple
                std::cout << "Eat apple\n";
                if (ultraTail)
                {
                    PlayerBit* tail = new PlayerBit(ultraTail);
                    tail->parent = ultraTail;
                    tail->tail = nullptr;
                    tail->gridPosition = ultraTail->prevPosition;

                    ultraTail->tail = tail;
                    ultraTail = tail;
                }
                else
                {
                    PlayerBit* tail = new PlayerBit(&snakeHead);
                    tail->parent = &snakeHead;
                    tail->tail = nullptr;
                    tail->gridPosition = snakeHead.prevPosition;

                    snakeHead.tail = tail;
                    ultraTail = tail;
                }
                
                randomizeApplePosition();
            }
            if (snakeHead.gridPosition.x < 0 || snakeHead.gridPosition.x > gridWidth
                || snakeHead.gridPosition.y < 0 || snakeHead.gridPosition.y > gridHeight)
            {
                std::cout << "GAMEOVER!\n";
                
                return -1;
            }
            if (snakeHead.CheckCollideSelf())
            {
                std::cout << "Gameover!\n";
                
                return -1;
            }
        }

        window.clear();
        MainLoop();
        window.display();
    }


    return 0;
}
