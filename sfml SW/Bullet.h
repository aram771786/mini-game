#pragma once
#include <SFML/Graphics.hpp>

// 화면 위의 한 발 총알과 이동 상태를 관리한다.
class Bullet
{
public:
    Bullet(sf::Vector2f startPosition, float speed);
    void update(float deltaTime);
    void draw(sf::RenderWindow& window) const;
    sf::FloatRect getBounds() const;
    bool isOffScreen() const;

private:
    sf::CircleShape shape;
    float speed;
};
