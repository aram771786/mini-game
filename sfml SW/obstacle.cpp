#include "Obstacle.h"

// 위치, 크기, 왼쪽 이동 속도로 장애물을 만든다.
Obstacle::Obstacle(sf::Vector2f position, sf::Vector2f size, float obstacleSpeed)
    : shape(size), speed(obstacleSpeed)
{
    shape.setPosition(position);
    shape.setFillColor(sf::Color(115, 105, 120));
    shape.setOutlineColor(sf::Color(55, 45, 65));
    shape.setOutlineThickness(3.f);
}

// 장애물을 왼쪽으로 이동시킨다.
void Obstacle::update(float deltaTime)
{
    shape.move(-speed * deltaTime, 0.f);
}

// 장애물을 화면에 그린다.
void Obstacle::draw(sf::RenderWindow& window) const
{
    window.draw(shape);
}

// 총알 충돌 검사에 사용할 영역을 반환한다.
sf::FloatRect Obstacle::getBounds() const
{
    return shape.getGlobalBounds();
}

// 장애물의 중심 좌표를 반환한다.
sf::Vector2f Obstacle::getCenter() const
{
    const sf::Vector2f position = shape.getPosition();
    const sf::Vector2f size = shape.getSize();
    return sf::Vector2f(position.x + size.x / 2.f, position.y + size.y / 2.f);
}

// 장애물 전체가 화면 왼쪽을 지났는지 확인한다.
bool Obstacle::isOffScreen() const
{
    return shape.getPosition().x + shape.getSize().x < 0.f;
}

