#pragma once
#include <SFML/Graphics.hpp>

class PlayerBit {
public:
    sf::Vector2i gridPosition;
    sf::Vector2i prevPosition; // relevant mostly for head
    bool isHead = false;
    PlayerBit* parent;
    PlayerBit* tail;
    sf::Vector2i direction = sf::Vector2i({ 0,0 });
    //static int snakeLength;

    PlayerBit(PlayerBit* parentPtr = nullptr, PlayerBit* tailPtr = nullptr, sf::Vector2i pos = sf::Vector2i({ -1,-1 }));

    void RenderAll();

    void Move(int x, int y);

    void Move2();

    void setDirection(sf::Vector2i);

    bool CheckCollideSelf();

    bool IsCollideWith(sf::Vector2i p);
};

