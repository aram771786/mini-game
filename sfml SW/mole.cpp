#include "Mole.h"

// C++14 compatibility definition for the static constexpr member.
constexpr float Mole::HitRadius;

void Mole::setPosition(sf::Vector2f holePosition) { position = holePosition; }
void Mole::show() { visible = true; }
void Mole::hide() { visible = false; }
bool Mole::isVisible() const { return visible; }
sf::Vector2f Mole::getPosition() const { return position; }

// 간단한 원과 타원으로 두더지를 그린다.
void Mole::draw(sf::RenderWindow& window) const
{
    if (!visible) return;

    sf::CircleShape ear(16.f);
    ear.setFillColor(sf::Color(155, 95, 65));
    ear.setPosition(position.x - 42.f, position.y - 62.f);
    window.draw(ear);
    ear.setPosition(position.x + 10.f, position.y - 62.f);
    window.draw(ear);

    sf::CircleShape head(42.f);
    head.setFillColor(sf::Color(175, 112, 76));
    head.setPosition(position.x - 42.f, position.y - 65.f);
    window.draw(head);

    sf::CircleShape eye(5.f);
    eye.setFillColor(sf::Color(30, 25, 22));
    eye.setPosition(position.x - 18.f, position.y - 35.f);
    window.draw(eye);
    eye.setPosition(position.x + 12.f, position.y - 35.f);
    window.draw(eye);

    sf::CircleShape nose(12.f);
    nose.setFillColor(sf::Color(235, 155, 145));
    nose.setPosition(position.x - 12.f, position.y - 13.f);
    window.draw(nose);
}

// 마우스 클릭이 두더지 중심 반지름 50픽셀 안인지 확인한다.
bool Mole::hitTest(sf::Vector2f hammerCenter) const
{
    if (!visible) return false;

    const sf::Vector2f moleCenter(position.x, position.y - 25.f);
    const float dx = hammerCenter.x - moleCenter.x;
    const float dy = hammerCenter.y - moleCenter.y;
    return dx * dx + dy * dy <= HitRadius * HitRadius;
}


