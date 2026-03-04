#include<GL/glut.h>
int points[5][2] = {
    {250, 350},
    {300, 200},
    {150, 300},
    {350, 300},
    {200, 200}
};

void display(){
   glClear(GL_COLOR_BUFFER_BIT);
   glColor3f(1.0f, 0.0f, 0.0f); 
    glBegin(GL_LINE_LOOP); 
    
    for(int i = 0; i < 5; i++){
       glVertex2iv(points[i]);
    }
    
    glEnd();
    glFlush();
}

void init()
{
    glClearColor(1.0, 1.0, 1.0, 1.0); 
    glColor3f(0.0, 0.0, 0.0);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 500, 0, 500);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    
    glutCreateWindow("star drawing");

    init();
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}
