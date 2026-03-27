#include <GL/glut.h>
#include <cmath>


float tx1 = 1, ty1 = 1;
float tx2 = 3, ty2 = 1;
float tx3 = 2, ty3 = 3;


float theta = 45 * M_PI / 180.0;
void rotateOrigin(float &x, float &y) {
    float x_new = x * cos(theta) - y * sin(theta);
    float y_new = x * sin(theta) + y * cos(theta);
    x = x_new;
    y = y_new;
}


void rotateFixed(float &x, float &y, float fx, float fy) {
   
    x -= fx;
    y -= fy;
    
    float x_new = x * cos(theta) - y * sin(theta);
    float y_new = x * sin(theta) + y * cos(theta);
    
    x = x_new + fx;
    y = y_new + fy;
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    
    glColor3f(0,0,0); 
    glBegin(GL_LINES);
        glVertex2f(-5, 0); glVertex2f(5, 0); 
        glVertex2f(0, -5); glVertex2f(0, 5); 
    glEnd();

    
    glColor3f(0,0,0); 
    glBegin(GL_LINE_LOOP);
        glVertex2f(tx1, ty1);
        glVertex2f(tx2, ty2);
        glVertex2f(tx3, ty3);
    glEnd();

  
    float ox1 = tx1, oy1 = ty1;
    float ox2 = tx2, oy2 = ty2;
    float ox3 = tx3, oy3 = ty3;

    rotateOrigin(ox1, oy1);
    rotateOrigin(ox2, oy2);
    rotateOrigin(ox3, oy3);

    glBegin(GL_LINE_LOOP);
        glVertex2f(ox1, oy1);
        glVertex2f(ox2, oy2);
        glVertex2f(ox3, oy3);
    glEnd();

   
    float fx1 = tx1, fy1 = ty1;
    float fx2 = tx2, fy2 = ty2;
    float fx3 = tx3, fy3 = ty3;

    rotateFixed(fx1, fy1, 2, 2);
    rotateFixed(fx2, fy2, 2, 2);
    rotateFixed(fx3, fy3, 2, 2);

    glBegin(GL_LINE_LOOP);
        glVertex2f(fx1, fy1);
        glVertex2f(fx2, fy2);
        glVertex2f(fx3, fy3);
    glEnd();

    glFlush();
}

void init() {
    glClearColor(1,1,1,1);   
    gluOrtho2D(-5,5,-5,5);   
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitWindowSize(600,600);
    glutCreateWindow("Triangle Rotation");

    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
