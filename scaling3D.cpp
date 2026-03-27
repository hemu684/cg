#include<GL/glut.h>
#include<iostream>
using namespace std;

float tx, ty , tz;

void drawPyramid() {
    glBegin(GL_LINE_LOOP); 
        glVertex3f(-1.0, 0.0, -1.0);
        glVertex3f(1.0, 0.0, -1.0);
        glVertex3f(1.0, 0.0, 1.0);
        glVertex3f(-1.0, 0.0, 1.0);
    glEnd();

    glBegin(GL_LINES);
        
        glVertex3f(-1.0, 0.0, -1.0); glVertex3f(0.0, 2.0, 0.0);
        glVertex3f(1.0, 0.0, -1.0); glVertex3f(0.0, 2.0, 0.0);
        glVertex3f(1.0, 0.0, 1.0); glVertex3f(0.0, 2.0, 0.0);
        glVertex3f(-1.0, 0.0, 1.0); glVertex3f(0.0, 2.0, 0.0);
    glEnd();
}

void display(){
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    
    gluLookAt(6,6,6, 0,0,0, 0,1,0);

    // -------- Original Pyramid --------
    glColor3f(1,1,1); 
    glPushMatrix();
        drawPyramid();
    glPopMatrix();

    // -------- Translated Pyramid --------
    glColor3f(1,0,0); 
    glPushMatrix();
        glScalef(tx, ty, tz);
        drawPyramid();
    glPopMatrix();

    glutSwapBuffers();
}

void init(){
   glClearColor(0,0,0,1);
    glEnable(GL_DEPTH_TEST);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, 1.0, 1.0, 100.0);
}
int main(int argc, char**argv){

    cout << "Enter translation values (tx ty tz): ";
    cin >> tx >> ty >> tz;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(600, 600);
    glutCreateWindow("3D pyramid scaling");
    
    init();
    glutDisplayFunc(display);

    glutMainLoop();
    return 0;

}
