#include <GL/glut.h>
#include <iostream>
using namespace std;

float tx, ty, tz;

// Draw cube
void drawCube() {
    glutWireCube(2.0); // cube size
}

// Display function
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Camera setup
    gluLookAt(6, 6, 6,   
              0, 0, 0,   
              0, 1, 0);  

    // -------- Original Cube --------
    glColor3f(1, 1, 1); 
    glPushMatrix();
        drawCube();
    glPopMatrix();

    // -------- Translated Cube --------
    glColor3f(1, 0, 0); 
    glPushMatrix();
        glTranslatef(tx, ty, tz);
        drawCube();
    glPopMatrix();

    glutSwapBuffers();
}

// Initialization
void init() {
    glClearColor(0, 0, 0, 1); 
    glEnable(GL_DEPTH_TEST);

    // Projection setup
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, 1.0, 1.0, 100.0);
}

// Main
int main(int argc, char** argv) {

    cout << "Enter translation values (tx ty tz): ";
    cin >> tx >> ty >> tz;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(600, 600);
    glutCreateWindow("3D Cube Translation");

    init();
    glutDisplayFunc(display);

    glutMainLoop();
    return 0;
}
