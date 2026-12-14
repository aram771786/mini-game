#include "Hammer.h"
#include "Mole.h"

void Hammer::startSwing()
{
    swinging = true;
    swingClock.restart();
}

void Hammer::update()
{
    if (swinging && swingClock.getElapsedTime().asSeconds() >= 0.2f)
        swinging = false;
}

float Hammer::getAngle() const
{
    if (!swinging) return 0.f;
    const float progress = swingClock.getElapsedTime().asSeconds() / 0.2f;
    return -55.f * (1.f - progress);
}

// 노란 범위 원과 뿅망치를 마우스 위치에 그린다.
void Hammer::draw(sf::RenderWindow& window, sf::Vector2i mousePosition) const
{
    const sf::Vector2f center(
        static_cast<float>(mousePosition.x),
        static_cast<float>(mousePosition.y)
    );

    // 이 원의 반지름은 실제 두더지 명중 판정과 동일하다.
    sf::CircleShape range(Mole::HitRadius);
    range.setOrigin(Mole::HitRadius, Mole::HitRadius);
    range.setPosition(center);
    range.setFillColor(sf::Color::Transparent);
    range.setOutlineColor(sf::Color(255, 235, 80, 200));
    range.setOutlineThickness(3.f);
    window.draw(range);

    // 망치 부품을 마우스 중심을 기준으로 회전시킨다.
    sf::Transform transform;
    transform.translate(center);
    transform.rotate(getAngle());

    sf::RectangleShape handle(sf::Vector2f(14.f, 75.f));
    handle.setPosition(-7.f, -2.f);
    handle.setFillColor(sf::Color(135, 75, 38));
    handle.setOutlineColor(sf::Color(65, 40, 25));
    handle.setOutlineThickness(2.f);
    window.draw(handle, transform);

    sf::RectangleShape head(sf::Vector2f(76.f, 30.f));
    head.setPosition(-38.f, -15.f);
    head.setFillColor(sf::Color(235, 75, 105));
    head.setOutlineColor(sf::Color(100, 40, 50));
    head.setOutlineThickness(3.f);
    window.draw(head, transform);

    sf::CircleShape endCap(15.f);
    endCap.setFillColor(sf::Color(235, 75, 105));
    endCap.setOutlineColor(sf::Color(100, 40, 50));
    endCap.setOutlineThickness(3.f);
    endCap.setPosition(-51.f, -8.f);
    window.draw(endCap, transform);
    endCap.setPosition(21.f, -8.f);
    window.draw(endCap, transform);

    sf::RectangleShape stripe(sf::Vector2f(48.f, 4.f));
    stripe.setPosition(-24.f, -5.f);
    stripe.setFillColor(sf::Color(255, 190, 205));
    window.draw(stripe, transform);
}
