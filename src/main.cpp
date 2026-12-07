
#include <GL/freeglut.h>
#include "Game.h"

int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(1000, 700);
    glutInitWindowPosition(100, 100);

    glutCreateWindow("Space Gems: Catch the Galaxy");

    Game::instance().initialize();

    glutMainLoop();

    return 0;
}
