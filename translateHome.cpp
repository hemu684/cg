#include <GL/glut.h>
#include <iostream>
using namespace std;

// Rectangle
float rx1, ry1, rx2, ry2;

// Triangle
float tx1, ty1, tx2, ty2, tx3, ty3;

// Transformed
float trx1, try1, trx2, try2;
float ttx1, tty1, ttx2, tty2, ttx3, tty3;

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Rectangle (White)
    glColor3f(1,1,1);
    glBegin(GL_LINE_LOOP);
        glVertex2f(trx1, try1);
        glVertex2f(trx2, try1);
        glVertex2f(trx2, try2);
        glVertex2f(trx1, try2);
    glEnd();

    // Triangle (Red)
    glColor3f(1,0,0);
    glBegin(GL_TRIANGLES);
        glVertex2f(ttx1, tty1);
        glVertex2f(ttx2, tty2);
        glVertex2f(ttx3, tty3);
    glEnd();

    glFlush();
}

void init() {
    glClearColor(0,0,0,1);
    gluOrtho2D(-10, 20, -10, 20);
}

int main(int argc, char** argv) {

    cout << "Enter Rectangle (x1 y1 x2 y2): ";
    cin >> rx1 >> ry1 >> rx2 >> ry2;

    cout << "Enter Triangle (x1 y1 x2 y2 x3 y3): ";
    cin >> tx1 >> ty1 >> tx2 >> ty2 >> tx3 >> ty3;

    // ---- Rectangle Translation ----
    float shiftX = 5 - rx1;  // move left edge to x=5

    trx1 = rx1 + shiftX;
    try1 = ry1;
    trx2 = rx2 + shiftX;
    try2 = ry2;

    // ---- Triangle Placement ----

    // Rectangle center
    float rectCenterX = (trx1 + trx2) / 2;

    // Triangle center
    float triCenterX = (tx1 + tx2) / 2;

    float shiftTriX = rectCenterX - triCenterX;

    // Move triangle to top of rectangle
    float shiftTriY = try2 - ty1;

    ttx1 = tx1 + shiftTriX;
    tty1 = ty1 + shiftTriY;

    ttx2 = tx2 + shiftTriX;
    tty2 = ty2 + shiftTriY;

    ttx3 = tx3 + shiftTriX;
    tty3 = ty3 + shiftTriY;

    
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(600,600);
    glutCreateWindow("House Transformation");

    init();
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}
