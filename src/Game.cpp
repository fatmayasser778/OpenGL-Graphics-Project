
#include "Game.h"
#include "Renderer.h"
#include <cstdlib>


Game::Game()
{
    score = 0;
    lives = 3;

    spaceshipX = 0.0f;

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
    glClearColor(0.02f, 0.02f, 0.12f, 1.0f);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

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
    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    drawScene();

    glutSwapBuffers();
}

void Game::update(int value)
{
    if (gameStarted && !paused && !gameOver)
    {
        // Future gem and asteroid movement will be updated here.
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
        spaceshipX -= 0.08f;
    }
    else if (key == 'd' || key == 'D')
    {
        spaceshipX += 0.08f;
    }

    // Keep spaceship inside the screen.
    if (spaceshipX < -0.85f)
        spaceshipX = -0.85f;

    if (spaceshipX > 0.85f)
        spaceshipX = 0.85f;

    glutPostRedisplay();
}

void Game::handleSpecialKey(int key)
{
    if (!gameStarted || paused || gameOver)
        return;

    if (key == GLUT_KEY_LEFT)
    {
        spaceshipX -= 0.08f;
    }
    else if (key == GLUT_KEY_RIGHT)
    {
        spaceshipX += 0.08f;
    }

    if (spaceshipX < -0.85f)
        spaceshipX = -0.85f;

    if (spaceshipX > 0.85f)
        spaceshipX = 0.85f;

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
    lives = 3;

    spaceshipX = 0.0f;

    paused = false;
    gameOver = false;
}

void Game::drawScene()
{
    // Draw background stars and space lines.
    Renderer::drawBackground();

    // Draw the spaceship.
    Renderer::drawSpaceship(spaceshipX);

    // Collectibles and obstacle.
    Renderer::drawGem(-0.5f, 0.4f);
    Renderer::drawRubyHeart(-0.5f, 0.0f);
    Renderer::drawGoldenStar(0.5f, 0.0f);
    Renderer::drawAsteroid(0.5f, 0.4f);

    glColor3f(1.0f, 1.0f, 1.0f);

    drawText(-0.95f, 0.90f, "SPACE GEMS");
    drawText(-0.95f, 0.80f, "Score: 0");
    drawText(0.65f, 0.80f, "Lives: 3");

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
