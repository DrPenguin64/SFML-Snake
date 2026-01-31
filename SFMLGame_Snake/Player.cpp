class PlayerBit {
public:
    sf::Vector2i gridPosition;
    bool isHead = false;
    PlayerBit* parent;
    PlayerBit* tail;
    //static int snakeLength;

    PlayerBit(PlayerBit* parentPtr = nullptr, PlayerBit* tailPtr = nullptr, sf::Vector2i pos = sf::Vector2i({ -1,-1 }))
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

    void RenderAll()
    {
        sf::CircleShape circle = sf::CircleShape(squareSize / 2);
        circle.setFillColor(sf::Color::Red);
        sf::Vector2i i = grid2Pixels(this->gridPosition);
        circle.setPosition(sf::Vector2f({ i.x, i.y }));
        window.draw(circle);
        if (tail != nullptr) tail->RenderAll();
    }

    void Move(int x, int y)
    {
        if (isHead)
        {
            tail->Move2();
            gridPosition = sf::Vector2i({ gridPosition.x + x, gridPosition.y + y });
        }
    }

    void Move2()
    {
        if (tail != nullptr) tail->Move2();
        gridPosition = parent->gridPosition;
    }
};