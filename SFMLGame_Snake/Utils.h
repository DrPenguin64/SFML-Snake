#pragma once

#include <SFML/Graphics.hpp>

int randomInt(int x, int y);

sf::Vector2i pixels2Grid(sf::Vector2f pixels);

sf::Vector2i grid2Pixels(sf::Vector2i grid);

sf::Vector2i grid2Pixels(sf::Vector2f grid);