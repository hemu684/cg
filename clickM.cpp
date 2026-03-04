#include <GL/glut.h>
#include <vector>

using namespace std;

vector<int> xPts, yPts;
int winWidth = 500, winHeight = 500;

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(0.0, 0.0, 0.0);
    glBegin(GL_POINTS);
    for (int i = 0; i < xPts.size(); i++)
    {
        glVertex2i(xPts[i], yPts[i]);
    }
    glEnd();

    glFlush();
}

// Mouse callback function
void mouse(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        // Convert window coordinates to OpenGL coordinates
        xPts.push_back(x);
        yPts.push_back(winHeight - y);

        glutPostRedisplay();   // Refresh screen
    }
}

void init()
{
    glClearColor(1.0, 1.0, 1.0, 1.0);
    glColor3f(0.0, 0.0, 0.0);
    glPointSize(5.0);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, winWidth, 0, winHeight);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(winWidth, winHeight);
    glutCreateWindow("Click to Draw Points");

    init();
    glutDisplayFunc(display);
    glutMouseFunc(mouse);   // Register mouse callback
    glutMainLoop();

    return 0;
}

