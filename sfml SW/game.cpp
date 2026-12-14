#include "Game.h"

#include <algorithm> // std::max, std::remove_if
#include <cmath>     // std::cos, std::sin
#include <string>    // std::to_string

// 두 게임의 제한 시간이다.
// 원하는 시간(초)으로 이 숫자만 바꾸면 된다.
constexpr float GameDurationSeconds = 60.f;

// 2단계에서 300점을 얻으면 슈팅 게임을 클리어한다.
constexpr int ShooterClearScore = 300;

// 창과 배경, 화면에 표시할 글자를 준비한다.
Game::Game()
    : window(sf::VideoMode(800, 600), "Mole then Shooter"),
    background(sf::Vector2f(800.f, 600.f))
{
    // 화면을 초당 최대 60번 갱신한다.
    window.setFramerateLimit(60);

    // 첫 단계에서는 뿅망치를 마우스 커서처럼 보여주기 위해 기본 커서를 숨긴다.
    window.setMouseCursorVisible(false);

    // 잔디색 배경을 설정한다.
    background.setFillColor(sf::Color(115, 180, 90));

    // Windows 기본 Arial 폰트를 불러온다.
    if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf"))
    {
        // 폰트를 못 불러오면 글자 표시가 불가능하므로 창을 닫는다.
        window.close();
        return;
    }

    // 점수 표시 글자의 모양을 설정한다.
    scoreText.setFont(font);
    scoreText.setCharacterSize(22);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setOutlineColor(sf::Color(40, 30, 20));
    scoreText.setOutlineThickness(2.f);
    scoreText.setPosition(18.f, 14.f);

    // 남은 시간 표시 글자의 모양을 설정한다.
    timeText.setFont(font);
    timeText.setCharacterSize(24);
    timeText.setFillColor(sf::Color::White);
    timeText.setOutlineColor(sf::Color(40, 30, 20));
    timeText.setOutlineThickness(2.f);
    timeText.setPosition(680.f, 14.f);

    // 슈팅 단계에서 장애물에 부딪힌 횟수를 보여준다.
    hitText.setFont(font);
    hitText.setCharacterSize(22);
    hitText.setFillColor(sf::Color::White);
    hitText.setOutlineColor(sf::Color(40, 30, 20));
    hitText.setOutlineThickness(2.f);
    hitText.setPosition(500.f, 14.f);

    // 맞았을 때 나타나는 +10 글자의 모양을 설정한다.
    popupText.setFont(font);
    popupText.setCharacterSize(32);
    popupText.setFillColor(sf::Color(255, 230, 80));
    popupText.setOutlineColor(sf::Color(70, 45, 20));
    popupText.setOutlineThickness(2.f);

    // 단계 전환 안내 글자의 모양을 설정한다.
    stageText.setFont(font);
    stageText.setCharacterSize(38);
    stageText.setFillColor(sf::Color::White);
    stageText.setOutlineColor(sf::Color(40, 30, 20));
    stageText.setOutlineThickness(3.f);
    stageText.setPosition(175.f, 255.f);

    // 클리어 또는 게임 오버 안내 글자의 모양을 설정한다.
    gameOverText.setFont(font);
    gameOverText.setCharacterSize(38);
    gameOverText.setFillColor(sf::Color::White);
    gameOverText.setOutlineColor(sf::Color(40, 30, 20));
    gameOverText.setOutlineThickness(3.f);
    gameOverText.setPosition(150.f, 250.f);
}

// 프로그램의 메인 반복문이다.
// 입력을 확인하고, 게임 상태를 업데이트하고, 화면을 그린다.
void Game::run()
{
    while (window.isOpen())
    {
        processEvents();
        update();
        draw();
    }
}

// 창 닫기와 1단계의 마우스 클릭을 처리한다.
void Game::processEvents()
{
    sf::Event event;

    // 대기 중인 모든 이벤트를 확인한다.
    while (window.pollEvent(event))
    {
        // 창의 닫기 버튼을 누르면 프로그램을 끝낸다.
        if (event.type == sf::Event::Closed)
        {
            window.close();
        }

        // 두더지 게임에서만 마우스 클릭으로 점수를 얻는다.
        if (gameStage == 1 &&
            !transitioning &&
            !gameOver &&
            event.type == sf::Event::MouseButtonPressed &&
            event.mouseButton.button == sf::Mouse::Left)
        {
            // 클릭할 때 뿅망치 휘두르기 애니메이션을 시작한다.
            hammer.startSwing();

            // 마우스 클릭이 발생한 창 내부 좌표를 가져온다.
            const sf::Vector2f clickPosition(
                static_cast<float>(event.mouseButton.x),
                static_cast<float>(event.mouseButton.y)
            );

            // 두더지 판정 범위 안을 눌렀다면 명중 처리한다.
            if (mole.hitTest(clickPosition))
            {
                registerMoleHit();
            }
        }
    }
}

// 매 프레임마다 게임 상태를 업데이트한다.
void Game::update()
{
    // 이전 프레임 이후 흐른 시간을 초 단위로 계산한다.
    const float deltaTime = frameClock.restart().asSeconds();

    // 뿅망치 애니메이션 상태를 갱신한다.
    hammer.update();

    // 명중 효과 파티클의 위치와 수명을 갱신한다.
    updateParticles(deltaTime);

    // 게임이 끝난 뒤에는 게임 상태를 더 바꾸지 않는다.
    if (gameOver)
    {
        return;
    }

    // 단계 전환 문구가 보이는 동안에는 게임을 잠시 멈춘다.
    if (transitioning)
    {
        // 안내 문구를 1.8초 동안 보여준 뒤 새 단계 시간을 시작한다.
        if (stageClock.getElapsedTime().asSeconds() >= 1.8f)
        {
            transitioning = false;
            gameClock.restart();
            moleSpawnClock.restart();
            obstacleSpawnClock.restart();
            bulletSpawnClock.restart();
        }

        return;
    }

    // 현재 단계의 제한 시간이 끝났는지 확인한다.
    if (gameClock.getElapsedTime().asSeconds() >= GameDurationSeconds)
    {
        gameOver = true;
        mole.hide();

        // 제한 시간 안에 2단계 목표를 달성했는지에 따라 문구를 다르게 한다.
        if (gameStage == 2)
        {
            gameOverText.setString(
                "TIME UP! Score: " + std::to_string(stageScore) + " / 300"
            );
            window.setTitle("Time up! Shooter score: " + std::to_string(stageScore));
        }
        else
        {
            gameOverText.setString(
                "TIME UP! Score: " + std::to_string(stageScore) + " / 300"
            );
            window.setTitle("Time up! Mole score: " + std::to_string(stageScore));
        }

        return;
    }

    // 현재 단계에 맞는 게임 로직을 실행한다.
    if (gameStage == 1)
    {
        updateMoleGame();
    }
    else
    {
        updateShooterGame(deltaTime);
    }
}

// 1단계: 두더지를 등장시키고 일정 시간 뒤 숨긴다.
void Game::updateMoleGame()
{
    // 두더지가 숨은 뒤 다음 두더지가 나오기까지 기다리는 시간이다.
    const float spawnDelay = 0.55f;

    // 두더지가 없고 대기 시간이 지났으면 새 두더지를 등장시킨다.
    if (!mole.isVisible() &&
        moleSpawnClock.getElapsedTime().asSeconds() >= spawnDelay)
    {
        spawnMole();
    }

    // 두더지가 1초 동안 나와 있었다면 구멍으로 숨긴다.
    if (mole.isVisible() &&
        moleClock.getElapsedTime().asSeconds() >= 1.f)
    {
        mole.hide();
        moleSpawnClock.restart();
    }
}

// 2단계: 플레이어를 움직이고, 총알과 장애물을 처리한다.
void Game::updateShooterGame(float deltaTime)
{
    // ------------------------------
    // 플레이어 위아래 이동
    // ------------------------------

    // 플레이어의 이동 속도: 초당 350픽셀
    const float playerSpeed = 350.f;

    // W 키 또는 위쪽 화살표를 누르고 있으면 위로 움직인다.
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
    {
        playerY -= playerSpeed * deltaTime;
    }

    // S 키 또는 아래쪽 화살표를 누르고 있으면 아래로 움직인다.
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
    {
        playerY += playerSpeed * deltaTime;
    }

    // 플레이어가 창 위나 아래로 사라지지 않게 제한한다.
    if (playerY < 60.f)
    {
        playerY = 60.f;
    }
    if (playerY > 560.f)
    {
        playerY = 560.f;
    }

    // ------------------------------
    // 총알 자동 발사
    // ------------------------------

    // 총알 발사 간격이다.
    // 0.75초마다 발사하므로 이전보다 총알이 덜 나온다.
    const float bulletFireInterval = 0.75f;

    if (bulletSpawnClock.getElapsedTime().asSeconds() >= bulletFireInterval)
    {
        // 플레이어의 현재 높이에서 총알을 발사한다.
        bullets.emplace_back(
            sf::Vector2f(115.f, playerY),
            500.f
        );

        // 다음 발사까지의 시간을 다시 측정한다.
        bulletSpawnClock.restart();
    }

    // ------------------------------
    // 장애물 더 자주 생성
    // ------------------------------

    // 장애물이 나오는 간격이다.
    // 0.42초마다 장애물 하나가 생겨 화면에 장애물이 더 많아진다.
    const float obstacleSpawnInterval = 0.42f;

    if (obstacleSpawnClock.getElapsedTime().asSeconds() >= obstacleSpawnInterval)
    {
        spawnObstacle();
        obstacleSpawnClock.restart();
    }

    // ------------------------------
    // 물체 이동
    // ------------------------------

    // 총알은 오른쪽으로 움직인다.
    for (auto& bullet : bullets)
    {
        bullet.update(deltaTime);
    }

    // 장애물은 왼쪽으로 움직인다.
    for (auto& obstacle : obstacles)
    {
        obstacle.update(deltaTime);
    }

    // ------------------------------
    // 총알과 장애물 충돌 검사
    // ------------------------------

    // 총알 하나가 장애물 하나와 부딪히면 둘 다 제거한다.
    for (std::size_t bulletIndex = 0;
        bulletIndex < bullets.size();)
    {
        bool bulletWasRemoved = false;

        // 이 총알과 겹치는 장애물이 있는지 확인한다.
        for (std::size_t obstacleIndex = 0;
            obstacleIndex < obstacles.size();
            ++obstacleIndex)
        {
            if (bullets[bulletIndex].getBounds().intersects(
                obstacles[obstacleIndex].getBounds()))
            {
                // 파괴 효과가 나타날 장애물 중심 위치를 저장한다.
                const sf::Vector2f impact =
                    obstacles[obstacleIndex].getCenter();

                // 장애물 파괴 점수를 더하고 파티클 효과를 만든다.
                addPoints(impact);

                // 맞은 총알과 장애물을 목록에서 제거한다.
                bullets.erase(bullets.begin() + bulletIndex);
                obstacles.erase(obstacles.begin() + obstacleIndex);
                bulletWasRemoved = true;

                // 2단계 클리어가 되면 더 충돌을 처리하지 않는다.
                if (gameOver)
                {
                    return;
                }

                // 총알 하나는 장애물 하나만 부수게 한다.
                break;
            }
        }

        // 총알이 지워지지 않았으면 다음 총알로 넘어간다.
        if (!bulletWasRemoved)
        {
            ++bulletIndex;
        }
    }

    // 화면 오른쪽을 벗어난 총알을 제거한다.
    bullets.erase(
        std::remove_if(
            bullets.begin(),
            bullets.end(),
            [](const Bullet& bullet)
            {
                return bullet.isOffScreen();
            }
        ),
        bullets.end()
    );

    // ------------------------------
    // 플레이어와 장애물의 충돌 검사
    // ------------------------------

    // 플레이어 모양과 총구를 포함하는 간단한 충돌 사각형을 만든다.
    const sf::FloatRect playerBounds(
        35.f,
        playerY - 20.f,
        90.f,
        40.f
    );

    // 플레이어와 겹친 장애물은 제거하고 충돌 횟수를 올린다.
    for (std::size_t obstacleIndex = 0;
        obstacleIndex < obstacles.size();)
    {
        if (obstacles[obstacleIndex].getBounds().intersects(playerBounds))
        {
            // 충돌 위치에서 작은 파티클 효과를 만든다.
            createHitParticles(obstacles[obstacleIndex].getCenter());

            // 부딪힌 장애물은 화면에서 제거한다.
            obstacles.erase(obstacles.begin() + obstacleIndex);

            // 충돌 횟수를 1회 올린다.
            ++collisionCount;

            // 세 번째 충돌이면 즉시 게임을 끝낸다.
            if (collisionCount >= 3)
            {
                gameOver = true;
                gameOverText.setString("GAME OVER! Hit 3 times");
                window.setTitle(
                    "Game Over! Hit 3 times. Total: " +
                    std::to_string(totalScore)
                );
                return;
            }
        }
        else
        {
            // 부딪히지 않았으면 다음 장애물을 검사한다.
            ++obstacleIndex;
        }
    }
    // 화면 왼쪽을 벗어난 장애물을 제거한다.
    // 놓친 장애물은 점수를 깎지 않는다.
    obstacles.erase(
        std::remove_if(
            obstacles.begin(),
            obstacles.end(),
            [](const Obstacle& obstacle)
            {
                return obstacle.isOffScreen();
            }
        ),
        obstacles.end()
    );
}

// 1단계의 9개 구멍 중 하나를 골라 두더지를 등장시킨다.
void Game::spawnMole()
{
    // 0부터 8까지 무작위 숫자를 뽑아 구멍 번호로 사용한다.
    const int holeIndex = chooseHole(randomEngine);

    // 해당 구멍의 위치에 두더지를 놓는다.
    mole.setPosition(holes[holeIndex]);

    // 두더지가 화면에 보이게 한다.
    mole.show();

    // 두더지가 나온 시간을 기록한다.
    moleClock.restart();

    // 다음 등장 간격 시계를 다시 시작한다.
    moleSpawnClock.restart();
}

// 화면 오른쪽에 크기, 높이, 속도가 다른 장애물을 생성한다.
void Game::spawnObstacle()
{
    // 장애물의 가로와 세로 크기를 각각 무작위로 선택한다.
    const float width = static_cast<float>(obstacleWidth(randomEngine));
    const float height = static_cast<float>(obstacleHeight(randomEngine));

    // 장애물의 세로 중심 위치를 무작위로 선택한다.
    const float centerY = static_cast<float>(obstacleY(randomEngine));

    // 장애물의 왼쪽 이동 속도를 무작위로 선택한다.
    const float speed = static_cast<float>(obstacleSpeed(randomEngine));

    // 장애물 위치는 왼쪽 위 기준이므로 중심에서 높이의 절반을 뺀다.
    obstacles.emplace_back(
        sf::Vector2f(830.f, centerY - height / 2.f),
        sf::Vector2f(width, height),
        speed
    );
}

// 두더지를 맞혔을 때 처리한다.
void Game::registerMoleHit()
{
    // 두더지가 나온 구멍 위치를 저장한다.
    const sf::Vector2f position = mole.getPosition();

    // 맞은 두더지를 숨긴다.
    mole.hide();

    // 다음 두더지 등장 대기 시간을 다시 시작한다.
    moleSpawnClock.restart();

    // 점수를 더하고 두더지 위치에 명중 효과를 만든다.
    addPoints(sf::Vector2f(position.x, position.y - 25.f));

    // 첫 번째 게임에서 300점에 도달하면 두 번째 게임으로 이동한다.
    if (stageScore >= 300)
    {
        startShooterGame();
    }
}

// 두더지나 장애물을 맞혔을 때 점수와 효과를 공통 처리한다.
void Game::addPoints(sf::Vector2f effectPosition)
{
    // 현재 게임 점수를 10점 올린다.
    stageScore += 10;

    // 전체 누적 점수도 10점 올린다.
    totalScore += 10;

    // +10 표시가 나타날 위치를 맞은 곳 위쪽으로 정한다.
    popupPosition = sf::Vector2f(
        effectPosition.x - 20.f,
        effectPosition.y - 45.f
    );

    // 표시할 글자와 표시 시작 시간을 설정한다.
    popupText.setString("+10");
    popupClock.restart();
    showPopup = true;

    // 맞은 위치에서 색깔 파티클을 만든다.
    createHitParticles(effectPosition);

    // 두 번째 게임에서 300점을 얻으면 클리어한다.
    if (gameStage == 2 && stageScore >= ShooterClearScore)
    {
        gameOver = true;
        gameOverText.setString(
            "STAGE 2 CLEAR! Total: " + std::to_string(totalScore)
        );
        window.setTitle(
            "STAGE 2 CLEAR! Total score: " + std::to_string(totalScore)
        );
    }
}

// 명중 위치에서 12개의 파티클을 사방으로 퍼뜨린다.
void Game::createHitParticles(sf::Vector2f position)
{
    const float pi = 3.14159265f;

    // 파티클 12개를 원을 따라 균등한 방향으로 발사한다.
    for (int i = 0; i < 12; ++i)
    {
        const float angle = (2.f * pi * i) / 12.f;
        const float speed = 100.f + (i % 3) * 45.f;
        const float radius = 4.f + static_cast<float>(i % 3);

        // 모양, 속도, 수명을 가진 파티클을 만든다.
        Particle particle{
            sf::CircleShape(radius),
            sf::Vector2f(
                std::cos(angle) * speed,
                std::sin(angle) * speed
            ),
            0.55f
        };

        // 원의 기준점을 가운데로 맞춘다.
        particle.shape.setOrigin(radius, radius);

        // 맞은 위치에서 파티클이 시작하도록 한다.
        particle.shape.setPosition(position);

        // 파티클 색을 노랑, 분홍, 흰색으로 번갈아 정한다.
        if (i % 3 == 0)
        {
            particle.shape.setFillColor(sf::Color(255, 220, 70));
        }
        else if (i % 3 == 1)
        {
            particle.shape.setFillColor(sf::Color(255, 110, 130));
        }
        else
        {
            particle.shape.setFillColor(sf::Color::White);
        }

        // 파티클 목록에 추가한다.
        particles.push_back(particle);
    }
}

// 파티클을 움직이고 수명이 다 된 파티클을 목록에서 지운다.
void Game::updateParticles(float deltaTime)
{
    // 모든 파티클의 위치와 투명도를 갱신한다.
    for (auto& particle : particles)
    {
        // 남은 표시 시간을 줄인다.
        particle.life -= deltaTime;

        // 중력처럼 아래 방향 속도를 점점 높인다.
        particle.velocity.y += 350.f * deltaTime;

        // 프레임 시간에 맞춰 파티클 위치를 이동한다.
        particle.shape.move(
            particle.velocity.x * deltaTime,
            particle.velocity.y * deltaTime
        );

        // 남은 수명에 따라 투명도를 계산한다.
        const float fade = std::max(0.f, particle.life / 0.55f);
        sf::Color color = particle.shape.getFillColor();
        color.a = static_cast<sf::Uint8>(255.f * fade);
        particle.shape.setFillColor(color);
    }

    // 수명이 끝난 파티클을 제거한다.
    particles.erase(
        std::remove_if(
            particles.begin(),
            particles.end(),
            [](const Particle& particle)
            {
                return particle.life <= 0.f;
            }
        ),
        particles.end()
    );
}

// 첫 게임을 끝내고 자동 발사 슈팅 게임을 시작한다.
void Game::startShooterGame()
{
    // 게임 단계를 2로 바꾼다.
    gameStage = 2;

    // 두 번째 게임 점수는 0부터 시작한다.
    stageScore = 0;
    collisionCount = 0;

    // 화면에 남은 두더지를 숨긴다.
    mole.hide();

    // 기존 총알과 장애물 목록을 비운다.
    bullets.clear();
    obstacles.clear();

    // 단계 안내를 시작하고 표시할 문구를 정한다.
    transitioning = true;
    stageClock.restart();
    stageText.setString("STAGE 2 - AUTO SHOOT!");

    // 슈팅 게임에서는 기본 마우스 포인터를 다시 보이게 한다.
    window.setMouseCursorVisible(true);
}

// 현재 게임 단계에 맞는 화면과 점수, 시간을 그린다.
void Game::draw()
{
    // 이전 프레임의 화면을 지운다.
    window.clear();

    // 배경을 먼저 그린다.
    window.draw(background);

    // 첫 단계는 구멍과 두더지를 그린다.
    if (gameStage == 1)
    {
        drawHoles();
        mole.draw(window);
    }
    // 두 번째 단계는 플레이어와 자동 발사 게임을 그린다.
    else
    {
        drawShooter();
    }

    // 명중 효과 파티클들을 그린다.
    for (const auto& particle : particles)
    {
        window.draw(particle.shape);
    }

    // +10 표시를 위로 움직이며 점점 사라지게 한다.
    if (showPopup)
    {
        const float elapsed = popupClock.getElapsedTime().asSeconds();

        if (elapsed < 0.7f)
        {
            popupText.setPosition(
                popupPosition.x,
                popupPosition.y - elapsed * 45.f
            );

            sf::Color color(255, 230, 80);
            color.a = static_cast<sf::Uint8>(
                255.f * (1.f - elapsed / 0.7f)
                );
            popupText.setFillColor(color);
            window.draw(popupText);
        }
        else
        {
            showPopup = false;
        }
    }

    // 단계와 현재 점수, 전체 누적 점수를 표시한다.
    std::string scoreLabel =
        "Stage: " + std::to_string(gameStage) +
        "   Score: " + std::to_string(stageScore) + " / 300" +
        "   Total: " + std::to_string(totalScore);

    scoreText.setString(scoreLabel);
    window.draw(scoreText);

    // 남은 시간을 계산한다.
    int secondsLeft = static_cast<int>(GameDurationSeconds);

    // 단계 전환 중에는 게임 시간이 멈춰 있으므로 시간을 다시 계산하지 않는다.
    if (!transitioning && !gameOver)
    {
        secondsLeft = std::max(
            0,
            static_cast<int>(GameDurationSeconds) -
            static_cast<int>(gameClock.getElapsedTime().asSeconds())
        );
    }

    // 남은 시간을 화면 오른쪽 위에 표시한다.
    timeText.setString("Time: " + std::to_string(secondsLeft));
    window.draw(timeText);

    // 2단계에서는 장애물에 부딪힌 횟수를 화면에 표시한다.
    if (gameStage == 2)
    {
        hitText.setString("Hits: " + std::to_string(collisionCount) + " / 3");
        window.draw(hitText);
    }

    // 2단계로 이동할 때 안내 문구를 표시한다.
    if (transitioning)
    {
        window.draw(stageText);
    }

    // 게임 종료 또는 클리어 문구를 표시한다.
    if (gameOver)
    {
        window.draw(gameOverText);
    }

    // 첫 단계에서만 뿅망치와 범위 원을 그린다.
    if (gameStage == 1 && !transitioning && !gameOver)
    {
        hammer.draw(window, sf::Mouse::getPosition(window));
    }

    // 완성된 프레임을 창에 보여준다.
    window.display();
}

// 1단계에서 사용할 3 x 3 구멍을 그린다.
void Game::drawHoles()
{
    for (const auto& hole : holes)
    {
        // 구멍 바깥 흙 테두리
        sf::CircleShape dirt(55.f);
        dirt.setScale(1.35f, 0.45f);
        dirt.setPosition(hole.x - 74.f, hole.y + 15.f);
        dirt.setFillColor(sf::Color(120, 75, 45));
        window.draw(dirt);

        // 구멍 안쪽의 어두운 영역
        sf::CircleShape inside(45.f);
        inside.setScale(1.35f, 0.45f);
        inside.setPosition(hole.x - 61.f, hole.y + 20.f);
        inside.setFillColor(sf::Color(55, 38, 30));
        window.draw(inside);
    }
}

// 2단계의 플레이어, 총알, 장애물을 그린다.
void Game::drawShooter()
{
    // 5개의 점으로 오른쪽을 향한 우주선 모양을 만든다.
    sf::ConvexShape player(5);
    player.setPoint(0, sf::Vector2f(0.f, 20.f));
    player.setPoint(1, sf::Vector2f(38.f, 0.f));
    player.setPoint(2, sf::Vector2f(70.f, 20.f));
    player.setPoint(3, sf::Vector2f(38.f, 40.f));
    player.setPoint(4, sf::Vector2f(14.f, 32.f));

    // 우주선의 세로 위치는 키보드 입력에 따라 playerY가 바꾼다.
    player.setPosition(35.f, playerY - 20.f);
    player.setFillColor(sf::Color(70, 150, 230));
    player.setOutlineColor(sf::Color(25, 65, 120));
    player.setOutlineThickness(3.f);
    window.draw(player);

    // 총구도 우주선의 높이에 맞춰 움직인다.
    sf::RectangleShape barrel(sf::Vector2f(35.f, 10.f));
    barrel.setPosition(90.f, playerY - 5.f);
    barrel.setFillColor(sf::Color(45, 70, 100));
    window.draw(barrel);

    // 화면에 남아 있는 장애물을 전부 그린다.
    for (const auto& obstacle : obstacles)
    {
        obstacle.draw(window);
    }

    // 자동 발사된 총알을 전부 그린다.
    for (const auto& bullet : bullets)
    {
        bullet.draw(window);
    }
}
