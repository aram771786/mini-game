#pragma once
#include <SFML/Graphics.hpp>

// 마우스를 따라다니는 뿅망치와 명중 범위 원을 관리한다.
class Hammer
{
public:
    void startSwing();
    void update();
    void draw(sf::RenderWindow& window, sf::Vector2i mousePosition) const;

private:
    sf::Clock swingClock;
    bool swinging = false;
    float getAngle() const;
};


