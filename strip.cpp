#include <GL/glut.h>

int points[5][2] = {
    {50, 100},
    {100, 150},
    {150, 120},
    {200, 180},
    {250, 140}
};
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_STRIP);                
    for (int i = 0; i < 5; i++)
    {
        glVertex2iv(points[i]);
    }
    glEnd();

    glFlush();
}

void init()
{
    glClearColor(1.0, 1.0, 1.0, 1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 500, 0, 500);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Line Strip");

    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}

