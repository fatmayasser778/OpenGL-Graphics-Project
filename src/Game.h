
#ifndef GAME_H
#define GAME_H

#include <GL/freeglut.h>

class Game
{
public:
    Game();

    void initialize();
    void display();
    void update(int value);

    void handleKeyboard(unsigned char key);
    void handleSpecialKey(int key);
    void handleMouse(int button, int state, int x, int y);

    static Game& instance();

    static void displayCallback();
    static void timerCallback(int value);
    static void keyboardCallback(unsigned char key, int x, int y);
    static void specialKeyCallback(int key, int x, int y);
    static void mouseCallback(int button, int state, int x, int y);

private:
    int score;
    int lives;

    float spaceshipX;
    float spaceshipTargetX;
    float blueGemY;
    float rubyHeartY;
    float goldenStarY;
    float asteroidY;
    float elapsedGameTime;
    int lastUpdateTime;

    bool blueGemActive;
    bool rubyHeartActive;
    bool goldenStarActive;
    bool asteroidActive;

    bool paused;
    bool gameStarted;
    bool gameOver;

    void drawScene();
    void drawText(float x, float y, const char* text);
    void processCollisions();
    void resetGame();
};

#endif
