#include "Bullet.h"

// 발사 위치와 이동 속도를 받아 총알을 만든다.
Bullet::Bullet(sf::Vector2f startPosition, float bulletSpeed)
    : shape(9.f), speed(bulletSpeed)
{
    shape.setOrigin(9.f, 9.f);
    shape.setPosition(startPosition);
    shape.setFillColor(sf::Color(255, 230, 80));
    shape.setOutlineColor(sf::Color(255, 145, 40));
    shape.setOutlineThickness(2.f);
}

// 총알을 오른쪽으로 이동시킨다.
void Bullet::update(float deltaTime)
{
    shape.move(speed * deltaTime, 0.f);
}

// 총알을 화면에 그린다.
void Bullet::draw(sf::RenderWindow& window) const
{
    window.draw(shape);
}

// 충돌 검사에 사용할 총알의 사각형 영역을 반환한다.
sf::FloatRect Bullet::getBounds() const
{
    return shape.getGlobalBounds();
}

// 화면 오른쪽을 완전히 지나갔는지 확인한다.
bool Bullet::isOffScreen() const
{
    return shape.getPosition().x - 9.f > 800.f;
}
