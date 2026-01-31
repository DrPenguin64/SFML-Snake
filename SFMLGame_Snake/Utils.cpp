#include <random>
#include <SFML/Graphics.hpp>
extern int squareSize;
extern int gridWidth;
extern int gridHeight;

int randomInt(int x, int y) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(x, y); // inclusive
    return dist(gen);
}


sf::Vector2i pixels2Grid(sf::Vector2f pixels)
{
    // Todo: check for errors
    if ((int)pixels.x % squareSize != 0 || (int)pixels.y % squareSize != 0) throw std::invalid_argument("grid2Pixels: pixel coordinates must be multiples of squareSize");
    return sf::Vector2i({ (int)pixels.x / gridWidth, (int)pixels.y / gridHeight });
}

sf::Vector2i grid2Pixels(sf::Vector2i grid)
{
    // Todo: check for errors
    return sf::Vector2i({ squareSize * grid.x, squareSize * grid.y });
}

sf::Vector2i grid2Pixels(sf::Vector2f grid)
{
    // Todo: check for errors
    return sf::Vector2i({ squareSize * (int)grid.x, squareSize * (int)grid.y });
}