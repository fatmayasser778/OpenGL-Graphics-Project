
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

    paused = false;
    gameStarted = false;
    gameOver = false;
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

    if (gameStarted && !paused && !gameOver)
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
        if (gameStarted && !gameOver)
        {
            paused = !paused;
        }
    }

    if (key == 'r' || key == 'R')
    {
        resetGame();
        gameStarted = true;
    }

    if (!gameStarted || paused || gameOver)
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
    if (!gameStarted || paused || gameOver)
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
        if (!gameStarted || gameOver)
        {
            resetGame();
            gameStarted = true;
        }
        else if (paused)
        {
            paused = false;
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

    paused = false;
    gameOver = false;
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
            gameOver = true;
        }
    }
}

void Game::drawScene()
{
    // Draw background stars and space lines.
    Renderer::drawBackground();

    // Draw the spaceship.
    Renderer::drawSpaceship(spaceshipX);

    // Collectibles and obstacle.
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

    drawText(-0.95f, 0.90f, "SPACE GEMS");
    drawText(-0.95f, 0.80f, scoreText);
    drawText(0.65f, 0.80f, livesText);

    if (!gameStarted)
    {
        drawText(-0.30f, 0.0f, "CLICK TO START");
    }
    else if (paused)
    {
        drawText(-0.15f, 0.0f, "PAUSED");
    }
    else if (gameOver)
    {
        drawText(-0.20f, 0.0f, "GAME OVER");
    }

    drawText(-0.95f, -0.93f,
        "A/D or Arrows: Move | P: Pause | R: Reset | ESC: Exit");
}


void Game::drawText(float x, float y, const char* text)
{
    glRasterPos2f(x, y);

    while (*text)
    {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *text);
        text++;
    }
}
