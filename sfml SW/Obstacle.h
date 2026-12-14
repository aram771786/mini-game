#pragma once
#include <SFML/Graphics.hpp>

// 화면 오른쪽에서 나타나 왼쪽으로 움직이는 장애물이다.
class Obstacle
{
public:
    Obstacle(sf::Vector2f position, sf::Vector2f size, float speed);
    void update(float deltaTime);
    void draw(sf::RenderWindow& window) const;
    sf::FloatRect getBounds() const;
    sf::Vector2f getCenter() const;
    bool isOffScreen() const;

private:
    sf::RectangleShape shape;
    float speed;
};


