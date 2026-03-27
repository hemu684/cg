#include <GL/glut.h>
#include <iostream>
using namespace std;


float angle;


void drawPyramid() {
    glBegin(GL_LINE_LOOP); 
        glVertex3f(-1.0, 0.0, -1.0);
        glVertex3f(1.0, 0.0, -1.0);
        glVertex3f(1.0, 0.0, 1.0);
        glVertex3f(-1.0, 0.0, 1.0);
    glEnd();

    glBegin(GL_LINES); 
        glVertex3f(-1.0, 0.0, -1.0); glVertex3f(0.0, 2.0, 0.0);
        glVertex3f(1.0, 0.0, -1.0);  glVertex3f(0.0, 2.0, 0.0);
        glVertex3f(1.0, 0.0, 1.0);   glVertex3f(0.0, 2.0, 0.0);
        glVertex3f(-1.0, 0.0, 1.0);  glVertex3f(0.0, 2.0, 0.0);
    glEnd();
}


void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    
    gluLookAt(5,5,5, 0,0,0, 0,1,0);

    // -------- Original Pyramid --------
    glColor3f(1,1,1); 
    glPushMatrix();
        drawPyramid();
    glPopMatrix();

    // -------- Rotated Pyramid --------
    glColor3f(1,0,0); 
    glPushMatrix();
        glRotatef(angle, 1.0, 0.0, 0.0); 
        drawPyramid();
    glPopMatrix();

    glutSwapBuffers();
}

void init() {
    glClearColor(0,0,0,1);
    glEnable(GL_DEPTH_TEST);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, 1.0, 1.0, 100.0);
}

int main(int argc, char** argv) {
    cout << "Enter rotation angle (degrees) about X-axis: ";
    cin >> angle;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(600,600);
    glutCreateWindow("3D Pyramid Rotation About X-axis");

    init();
    glutDisplayFunc(display);

    glutMainLoop();
    return 0;
}
