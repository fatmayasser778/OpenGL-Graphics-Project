
#include "Game.h"
#include "Renderer.h"
#include "Collision2D.h"
#include "systems/ColorSystem.h"
#include <cstdio>
#include <cstdlib>

namespace
{
    const int STARTING_LIVES = 3;
    const int MAX_LIVES = 10;

    void updateFallingObject(
        float& y,
        float respawnY,
        float deltaSeconds,
        float fallingSpeed,
        bool& active)
    {
        y -= fallingSpeed * deltaSeconds;
        if (y < -1.25f)
        {
            y = respawnY;
            active = true;
        }
    }
}

Game::Game()
{
    score = 0;
    lives = STARTING_LIVES;

    spaceshipX = 0.0f;
    spaceshipTargetX = 0.0f;
    blueGemY = 0.4f;
    rubyHeartY = 0.0f;
    goldenStarY = 0.0f;
    asteroidY = 0.4f;
    elapsedGameTime = 0.0f;
    lastUpdateTime = 0;
    blueGemActive = true;
    rubyHeartActive = true;
    goldenStarActive = true;
    asteroidActive = true;

    state = GameState::StartScreen;
}

Game& Game::instance()
{
    static Game game;
    return game;
}

void Game::initialize()
{
    const ColorSystem::Color background = ColorSystem::backgroundAt(0.0f);
    glClearColor(background.red, background.green, background.blue, 1.0f);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    lastUpdateTime = glutGet(GLUT_ELAPSED_TIME);

    glutDisplayFunc(displayCallback);
    glutKeyboardFunc(keyboardCallback);
    glutSpecialFunc(specialKeyCallback);
    glutMouseFunc(mouseCallback);

    glutTimerFunc(16, timerCallback, 0);
}

void Game::displayCallback()
{
    instance().display();
}

void Game::timerCallback(int value)
{
    instance().update(value);
}

void Game::keyboardCallback(unsigned char key, int x, int y)
{
    instance().handleKeyboard(key);
}

void Game::specialKeyCallback(int key, int x, int y)
{
    instance().handleSpecialKey(key);
}

void Game::mouseCallback(int button, int state, int x, int y)
{
    instance().handleMouse(button, state, x, y);
}

void Game::display()
{
    const ColorSystem::Color background =
        ColorSystem::backgroundAt(elapsedGameTime);
    glClearColor(background.red, background.green, background.blue, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    drawScene();

    glutSwapBuffers();
}

void Game::update(int value)
{
    const int currentTime = glutGet(GLUT_ELAPSED_TIME);
    float deltaSeconds = (currentTime - lastUpdateTime) / 1000.0f;
    lastUpdateTime = currentTime;

    if (deltaSeconds < 0.0f)
    {
        deltaSeconds = 0.0f;
    }
    else if (deltaSeconds > 0.05f)
    {
        deltaSeconds = 0.05f;
    }

    if (state == GameState::Playing)
    {
        elapsedGameTime += deltaSeconds;
        float fallingSpeed = 0.22f + elapsedGameTime * 0.012f;
        if (fallingSpeed > 0.75f)
        {
            fallingSpeed = 0.75f;
        }

        updateFallingObject(
            blueGemY, 1.2f, deltaSeconds, fallingSpeed, blueGemActive);
        updateFallingObject(
            rubyHeartY, 1.55f, deltaSeconds, fallingSpeed, rubyHeartActive);
        updateFallingObject(
            goldenStarY, 1.9f, deltaSeconds, fallingSpeed, goldenStarActive);
        updateFallingObject(
            asteroidY, 1.35f, deltaSeconds, fallingSpeed, asteroidActive);

        const float movement = spaceshipTargetX - spaceshipX;
        if (movement > -0.001f && movement < 0.001f)
        {
            spaceshipX = spaceshipTargetX;
        }
        else
        {
            float movementFactor = deltaSeconds * 12.0f;
            if (movementFactor > 1.0f)
            {
                movementFactor = 1.0f;
            }
            spaceshipX += movement * movementFactor;
        }

        processCollisions();
    }

    glutPostRedisplay();
    glutTimerFunc(16, timerCallback, 0);
}

void Game::handleKeyboard(unsigned char key)
{
    if (key == 27)
    {
        exit(0);
    }

    if (key == 'p' || key == 'P')
    {
        if (state == GameState::Playing)
        {
            state = GameState::Paused;
        }
        else if (state == GameState::Paused)
        {
            state = GameState::Playing;
        }
        glutPostRedisplay();
        return;
    }

    if (key == 'r' || key == 'R')
    {
        resetGame();
        state = GameState::Playing;
        glutPostRedisplay();
        return;
    }

    if (state != GameState::Playing)
    {
        return;
    }

    if (key == 'a' || key == 'A')
    {
        spaceshipTargetX -= 0.08f;
    }
    else if (key == 'd' || key == 'D')
    {
        spaceshipTargetX += 0.08f;
    }

    // Keep spaceship inside the screen.
    if (spaceshipTargetX < -0.85f)
        spaceshipTargetX = -0.85f;

    if (spaceshipTargetX > 0.85f)
        spaceshipTargetX = 0.85f;

    glutPostRedisplay();
}

void Game::handleSpecialKey(int key)
{
    if (state != GameState::Playing)
        return;

    if (key == GLUT_KEY_LEFT)
    {
        spaceshipTargetX -= 0.08f;
    }
    else if (key == GLUT_KEY_RIGHT)
    {
        spaceshipTargetX += 0.08f;
    }

    if (spaceshipTargetX < -0.85f)
        spaceshipTargetX = -0.85f;

    if (spaceshipTargetX > 0.85f)
        spaceshipTargetX = 0.85f;

    glutPostRedisplay();
}

void Game::handleMouse(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        if (this->state == GameState::StartScreen ||
            this->state == GameState::GameOver)
        {
            resetGame();
            this->state = GameState::Playing;
        }
        else if (this->state == GameState::Paused)
        {
            this->state = GameState::Playing;
        }
    }

    glutPostRedisplay();
}

void Game::resetGame()
{
    score = 0;
    lives = STARTING_LIVES;

    spaceshipX = 0.0f;
    spaceshipTargetX = 0.0f;
    blueGemY = 0.4f;
    rubyHeartY = 0.0f;
    goldenStarY = 0.0f;
    asteroidY = 0.4f;
    elapsedGameTime = 0.0f;
    blueGemActive = true;
    rubyHeartActive = true;
    goldenStarActive = true;
    asteroidActive = true;

    state = GameState::StartScreen;
}

void Game::processCollisions()
{
    const Collision2D::Bounds spaceship = {
        spaceshipX, -0.65f, 0.15f, 0.15f
    };

    if (blueGemActive &&
        Collision2D::overlaps(
            spaceship, Collision2D::Bounds{-0.6f, blueGemY, 0.09f, 0.07f}))
    {
        ++score;
        blueGemActive = false;
    }

    if (rubyHeartActive &&
        Collision2D::overlaps(
            spaceship, Collision2D::Bounds{-0.2f, rubyHeartY, 0.11f, 0.12f}))
    {
        if (lives < MAX_LIVES)
        {
            ++lives;
        }
        rubyHeartActive = false;
    }

    if (goldenStarActive &&
        Collision2D::overlaps(
            spaceship, Collision2D::Bounds{0.25f, goldenStarY, 0.11f, 0.11f}))
    {
        score += 5;
        goldenStarActive = false;
    }

    if (asteroidActive &&
        Collision2D::overlaps(
            spaceship, Collision2D::Bounds{0.65f, asteroidY, 0.11f, 0.10f}))
    {
        --lives;
        asteroidActive = false;
        if (lives <= 0)
        {
            lives = 0;
            state = GameState::GameOver;
        }
    }
}

void Game::drawScene()
{
    Renderer::drawBackground();

    glColor3f(1.0f, 1.0f, 1.0f);
    void* const uiFont = GLUT_BITMAP_TIMES_ROMAN_24;

    if (state == GameState::StartScreen)
    {
        drawCenteredText(0.52f, "SPACE GEMS", uiFont, true);
        drawCenteredText(0.28f, "Collect diamonds and golden stars", uiFont, true);

        glColor3f(1.0f, 0.35f, 0.2f);
        drawCenteredText(0.12f, "WARNING: Avoid asteroids!", uiFont, true);

        glColor3f(1.0f, 1.0f, 1.0f);
        drawCenteredText(-0.02f, "Ruby hearts add lives (maximum 10)", uiFont, true);
        drawCenteredText(-0.16f, "Move: A/D or Left/Right", uiFont, true);
        drawCenteredText(-0.30f, "P: Pause | R: Restart | ESC: Exit", uiFont, true);
        drawCenteredText(-0.48f, "CLICK TO START", uiFont, true);
        return;
    }

    if (state == GameState::GameOver)
    {
        char finalScoreText[32];
        std::sprintf(finalScoreText, "Final Score: %d", score);
        glColor3f(1.0f, 0.3f, 0.2f);
        drawCenteredText(0.20f, "GAME OVER", uiFont, true);
        glColor3f(1.0f, 1.0f, 1.0f);
        drawCenteredText(0.02f, finalScoreText, uiFont, true);
        drawCenteredText(-0.16f, "Press R or click to play again", uiFont, true);
        return;
    }

    Renderer::drawSpaceship(spaceshipX);

    if (blueGemActive)
        Renderer::drawGem(-0.6f, blueGemY);
    if (rubyHeartActive)
        Renderer::drawRubyHeart(-0.2f, rubyHeartY);
    if (goldenStarActive)
        Renderer::drawGoldenStar(0.25f, goldenStarY);
    if (asteroidActive)
        Renderer::drawAsteroid(0.65f, asteroidY);

    glColor3f(1.0f, 1.0f, 1.0f);

    char scoreText[32];
    char livesText[32];
    std::sprintf(scoreText, "Score: %d", score);
    std::sprintf(livesText, "Lives: %d/%d", lives, MAX_LIVES);

    char statusText[64];
    std::sprintf(statusText, "%s   |   %s", scoreText, livesText);
    drawCenteredText(0.88f, statusText, uiFont, true);

    if (state == GameState::Paused)
    {
        glColor3f(1.0f, 0.85f, 0.2f);
        drawCenteredText(0.08f, "PAUSED", uiFont, true);
        glColor3f(1.0f, 1.0f, 1.0f);
        drawCenteredText(-0.08f, "Press P or click to resume", uiFont, true);
    }

    if (state == GameState::Playing)
    {
        drawCenteredText(-0.92f,
            "A/D or Arrows: Move | P: Pause | R: Reset | ESC: Exit",
            uiFont, true);
    }
}


void Game::drawCenteredText(float y, const char* text, void* font, bool bold)
{
    const int windowWidth = glutGet(GLUT_WINDOW_WIDTH);
    if (windowWidth <= 0)
    {
        return;
    }

    const int textWidth = glutBitmapLength(
        font, reinterpret_cast<const unsigned char*>(text));
    const float centeredX = -static_cast<float>(textWidth) / windowWidth;
    const int passCount = bold ? 2 : 1;

    for (int pass = 0; pass < passCount; ++pass)
    {
        const float boldOffset =
            static_cast<float>(pass) * 2.0f / windowWidth;
        glRasterPos2f(centeredX + boldOffset, y);

        for (const unsigned char* character =
                 reinterpret_cast<const unsigned char*>(text);
             *character;
             ++character)
        {
            glutBitmapCharacter(font, *character);
        }
    }
}
