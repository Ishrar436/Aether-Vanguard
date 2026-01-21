#include <GL/glut.h>
#include "GameManager.h"

static GameManager game;

static void displayCb()
{
    game.display();
}

static void reshapeCb(int w, int h)
{
    game.reshape(w, h);
}

static void keyDownCb(unsigned char key, int x, int y)
{
    game.keyDown(key, x, y);
}

static void keyUpCb(unsigned char key, int x, int y)
{
    game.keyUp(key, x, y);
}

static void mouseMoveCb(int x, int y)
{
    game.mouseMove(x, y);
}

static void mouseButtonCb(int button, int state, int x, int y)
{
    game.mouseButton(button, state, x, y);
}

static void timerCb(int)
{
    game.timerTick();
    glutTimerFunc(16, timerCb, 0);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);
    glutInitWindowSize(1280, 720);
    glutInitWindowPosition(40, 40);
    glutCreateWindow("Aether Vanguard");

    game.init();
    game.reshape(1280, 720);

    glutDisplayFunc(displayCb);
    glutReshapeFunc(reshapeCb);

    glutKeyboardFunc(keyDownCb);
    glutKeyboardUpFunc(keyUpCb);

    glutPassiveMotionFunc(mouseMoveCb);
    glutMotionFunc(mouseMoveCb);
    glutMouseFunc(mouseButtonCb);

    glutTimerFunc(16, timerCb, 0);

    glutMainLoop();
    return 0;
}
