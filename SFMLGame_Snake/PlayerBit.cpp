#include "PlayerBit.h"
#include "Utils.h"
#include <iostream>
#include <SFML/Graphics.hpp>
#include <random>
extern sf::RenderWindow window;
extern int snakeLength;
extern int squareSize;


PlayerBit::PlayerBit(PlayerBit* parentPtr, PlayerBit* tailPtr, sf::Vector2i pos)
{
    if (parentPtr == nullptr) isHead = true;
    parent = parentPtr;
    tail = tailPtr;
    if (parentPtr)
    {
        gridPosition = parentPtr->gridPosition;
    }
    snakeLength++;
}

bool PlayerBit::CheckCollideSelf()
{
    if (isHead)
    {
        if (tail) return tail->IsCollideWith(gridPosition);
        else return false;
    }
}

bool PlayerBit::IsCollideWith(sf::Vector2i p)
{
    if (gridPosition.x == p.x && gridPosition.y == p.y) return true;
    else {
        if (tail) return tail->IsCollideWith(p);
        else return false;
    }
}

void PlayerBit::RenderAll()
{
    sf::CircleShape circle = sf::CircleShape(squareSize / 2);
    if (isHead) circle.setFillColor(sf::Color::Magenta);
    else circle.setFillColor(sf::Color::Red);
    sf::Vector2i i = grid2Pixels(this->gridPosition);
    circle.setPosition(sf::Vector2f({ (float)i.x, (float)i.y }));
    window.draw(circle);
    if (tail) tail->RenderAll();
}

void PlayerBit::Move(int x, int y)
{
    if (isHead)
    {
        if (tail) tail->Move2();
        prevPosition = gridPosition;
        gridPosition = sf::Vector2i({ gridPosition.x + x, gridPosition.y + y });
    }
}

void PlayerBit::Move2()
{
    if (this->tail != nullptr) tail->Move2();
    prevPosition = gridPosition;
    gridPosition = parent->gridPosition;
}

void PlayerBit::setDirection(sf::Vector2i dir)
{
    if (isHead)
    {
        direction = dir;
    }
}