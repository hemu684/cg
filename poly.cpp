#include <GL/glut.h>
#include <cmath>
#include <iostream>

int sides;
float radius = 0.5f;

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    if (sides < 3)
        return;

    glBegin(GL_POLYGON);

    for (int i = 0; i < sides; i++)
    {
        float angle = 2.0f * M_PI * i / sides;
        float x = radius * cos(angle);
        float y = radius * sin(angle);
        glVertex2f(x, y);
    }

    glEnd();
    glFlush();
}

void init()
{
    glClearColor(1.0, 1.0, 1.0, 1.0);   
    
    glColor3f(0.0, 0.0, 0.0); 
             
}

int main(int argc, char** argv)
{
    std::cout << "Enter number of sides: ";
    std::cin >> sides;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Regular Polygon");

    init();
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}

