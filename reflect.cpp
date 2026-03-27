#include <GL/glut.h>
#include <iostream>
using namespace std;

// Original line points
float x1_in, y1_in, x2_in, y2_in;

// Reflected points
float rx1, ry1, rx2, ry2;
float rxy1, ryy1, rxy2, ryy2;

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Original line (White)
    glColor3f(1.0, 1.0, 1.0);
    glBegin(GL_LINES);
        glVertex2f(x1_in, y1_in);
        glVertex2f(x2_in, y2_in);
    glEnd();

    // Reflection about X-axis (Red)
    glColor3f(1.0, 0.0, 0.0);
    glBegin(GL_LINES);
        glVertex2f(rx1, ry1);
        glVertex2f(rx2, ry2);
    glEnd();

    // Reflection about Y-axis (Green)
    glColor3f(0.0, 1.0, 0.0);
    glBegin(GL_LINES);
        glVertex2f(rxy1, ryy1);
        glVertex2f(rxy2, ryy2);
    glEnd();

    glFlush();
}

void init() {
    glClearColor(0, 0, 0, 1);
    gluOrtho2D(-100, 100, -100, 100);
}

int main(int argc, char** argv) {

    cout << "Enter x1 y1: ";
    cin >> x1_in >> y1_in;

    cout << "Enter x2 y2: ";
    cin >> x2_in >> y2_in;

    // Reflection about X-axis
    rx1 = x1_in;
    ry1 = -y1_in;
    rx2 = x2_in;
    ry2 = -y2_in;

    // Reflection about Y-axis (applied after X reflection)
    rxy1 = -rx1;
    ryy1 = ry1;
    rxy2 = -rx2;
    ryy2 = ry2;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutCreateWindow("Line Reflection");

    init();
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}
