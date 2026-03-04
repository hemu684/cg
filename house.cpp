#include <GL/glut.h>

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    
    glColor3f(0.0, 0.0, 0.0);

    
    glBegin(GL_LINE_LOOP);
        glVertex2f(-0.5f, -0.5f);
        glVertex2f(0.5f, -0.5f);
        glVertex2f(0.5f, 0.0f);
        glVertex2f(-0.5f, 0.0f);
    glEnd();

   
    glBegin(GL_LINE_LOOP);
        glVertex2f(-0.5f, 0.0f);
        glVertex2f(0.5f, 0.0f);
        glVertex2f(0.0f, 0.5f);
    glEnd();

    
    glBegin(GL_LINE_LOOP);
        glVertex2f(-0.15f, -0.5f);
        glVertex2f(0.15f, -0.5f);
        glVertex2f(0.15f, -0.2f);
        glVertex2f(-0.15f, -0.2f);
    glEnd();

    
    glBegin(GL_LINE_LOOP);
       glVertex2f(0.2f, -0.4f);
       glVertex2f(0.3f, -0.4f);
       glVertex2f(0.3f, -0.3f);
       glVertex2f(0.2f, -0.3f);
    glEnd();

    glFlush();
}

void init()
{
    glClearColor(1.0, 1.0, 1.0, 1.0); 
    glColor3f(0.0, 0.0, 0.0);         
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1, 1, -1, 1);        
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Simple House");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}

