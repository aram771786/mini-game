#pragma once
#include <SFML/Graphics.hpp>
#include <array>
#include <random>
#include <vector>
#include "Bullet.h"
#include "Hammer.h"
#include "Mole.h"
#include "Obstacle.h"

// 두 게임 모드, 점수, 시간, 화면 업데이트를 관리한다.
class Game
{
public:
    Game();
    void run();

private:
    // 명중했을 때 튀는 파티클 하나의 정보를 담는다.
    struct Particle
    {
        sf::CircleShape shape;
        sf::Vector2f velocity;
        float life;
    };

    void processEvents();
    void update();
    void updateMoleGame();
    void updateShooterGame(float deltaTime);
    void draw();
    void drawHoles();
    void drawShooter();
    void spawnMole();
    void spawnObstacle();
    void registerMoleHit();
    void addPoints(sf::Vector2f effectPosition);
    void createHitParticles(sf::Vector2f position);
    void updateParticles(float deltaTime);
    void startShooterGame();

    sf::RenderWindow window;
    sf::Font font;
    sf::RectangleShape background;
    sf::Text scoreText;
    sf::Text timeText;
    sf::Text hitText;
    sf::Text popupText;
    sf::Text stageText;
    sf::Text gameOverText;

    // 첫 게임에서 두더지가 나올 3 x 3 구멍의 중심 좌표
    const std::array<sf::Vector2f, 9> holes = {
        sf::Vector2f(170.f, 150.f), sf::Vector2f(400.f, 150.f), sf::Vector2f(630.f, 150.f),
        sf::Vector2f(170.f, 320.f), sf::Vector2f(400.f, 320.f), sf::Vector2f(630.f, 320.f),
        sf::Vector2f(170.f, 490.f), sf::Vector2f(400.f, 490.f), sf::Vector2f(630.f, 490.f)
    };

    Mole mole;
    Hammer hammer;
    std::vector<Bullet> bullets;
    std::vector<Obstacle> obstacles;
    std::vector<Particle> particles;

    // 난수 엔진과 1단계/2단계의 무작위 선택 범위
    std::mt19937 randomEngine{ std::random_device{}() };
    std::uniform_int_distribution<int> chooseHole{ 0, 8 };
    std::uniform_int_distribution<int> obstacleY{ 90, 545 };
    std::uniform_int_distribution<int> obstacleWidth{ 42, 82 };
    std::uniform_int_distribution<int> obstacleHeight{ 42, 82 };
    std::uniform_int_distribution<int> obstacleSpeed{ 190, 320 };

    int gameStage = 1;             // 1: 두더지 게임, 2: 자동 발사 슈팅 게임
    int stageScore = 0;            // 현재 게임에서 얻은 점수
    int totalScore = 0;            // 모든 게임의 누적 점수
    int collisionCount = 0;        // 플레이어가 장애물과 부딪힌 횟수
    float playerY = 300.f;          // 2단계 플레이어의 세로 위치

    bool transitioning = false;    // 다음 게임 안내 중인지 여부
    bool gameOver = false;         // 제한 시간 종료 또는 클리어 여부
    bool showPopup = false;        // +10 효과가 표시 중인지 여부

    sf::Vector2f popupPosition{ 0.f, 0.f };

    sf::Clock gameClock;
    sf::Clock moleSpawnClock;
    sf::Clock moleClock;
    sf::Clock obstacleSpawnClock;
    sf::Clock bulletSpawnClock;
    sf::Clock stageClock;
    sf::Clock popupClock;
    sf::Clock frameClock;
};
