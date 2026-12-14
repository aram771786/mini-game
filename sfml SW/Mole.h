#pragma once
#include <SFML/Graphics.hpp>

// 두더지 한 마리의 위치, 표시 상태, 그리기, 명중 판정을 관리한다.
class Mole
{
public:
    void setPosition(sf::Vector2f holePosition);
    void show();
    void hide();
    bool isVisible() const;
    sf::Vector2f getPosition() const;
    void draw(sf::RenderWindow& window) const;
    bool hitTest(sf::Vector2f hammerCenter) const;

    // Hammer의 노란 범위 원과 같은 반지름을 사용한다.
    static constexpr float HitRadius = 50.f;

private:
    sf::Vector2f position{ 0.f, 0.f };
    bool visible = false;
};


