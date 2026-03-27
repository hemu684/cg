#include <GL/glut.h>
#include <cmath>
#include <string>


void drawText(float x, float y, const char* text) {
    glRasterPos2f(x, y);
    for (int i = 0; text[i] != '\0'; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, text[i]);
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    
    glColor3f(0.0, 0.0,1.0); 
    glLineWidth(1);
    glBegin(GL_LINES);
        glVertex2f(0, 0);
        glVertex2f(0, 5);
    glEnd();
    drawText(0.2, 5.2, "Original");

    
    float theta = 30 * M_PI / 180.0;
    float x_rot = 0 * cos(theta) - 5 * sin(theta);
    float y_rot = 0 * sin(theta) + 5 * cos(theta);

    glColor3f(0.0, 0.7, 0.0); 
    glBegin(GL_LINES);
        glVertex2f(0, 0);
        glVertex2f(x_rot, y_rot);
    glEnd();
    drawText(x_rot - 1, y_rot + 0.3, "Rotated 30 deg");

    
    float tx = 3, ty = 2;

    float x1_final = 0 + tx;
    float y1_final = 0 + ty;

    float x2_final = x_rot + tx;
    float y2_final = y_rot + ty;

    glColor3f(1.0, 0.0, 0.0); 
    glLineWidth(3);
    glBegin(GL_LINES);
        glVertex2f(x1_final, y1_final);
        glVertex2f(x2_final, y2_final);
    glEnd();
    drawText(x2_final + 0.2, y2_final, "Final");

    // axis
    glColor3f(0.0, 0.0, 0.0);

  
  glEnable(GL_LINE_STIPPLE);

  
  glLineStipple(1, 0x00FF);

  glBegin(GL_LINES);
    glVertex2f(-10, 0);
    glVertex2f(10, 0);

    glVertex2f(0, -10);
    glVertex2f(0, 10);
  glEnd();

  
  glDisable(GL_LINE_STIPPLE);

    glFlush();
}

void init() {
    glClearColor(1, 1, 1, 1); 

    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(-10, 10, -10, 10); 
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitWindowSize(700, 700);
    glutCreateWindow("Ladder Transformation Visualization");

    init();
    glutDisplayFunc(display);

    glutMainLoop();
    return 0;
}
