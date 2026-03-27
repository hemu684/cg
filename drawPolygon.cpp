#include <GL/glut.h>
#include <iostream>
using namespace std;

int n;
float poly[20][2];

float boundaryColor[3] = {1.0, 1.0, 1.0}; 
float fillColor[3] = {1.0, 0.0, 0.0};     

// Get pixel color
void getPixel(int x, int y, float color[3]) {
    glReadPixels(x, y, 1, 1, GL_RGB, GL_FLOAT, color);
}

// Set pixel color
void setPixel(int x, int y, float color[3]) {
    glColor3fv(color);
    glBegin(GL_POINTS);
        glVertex2i(x, y);
    glEnd();
    glFlush();
}

// Boundary Fill Algorithm
void boundaryFill(int x, int y) {
    float color[3];
    getPixel(x, y, color);

    if ((color[0] != boundaryColor[0] || color[1] != boundaryColor[1] || color[2] != boundaryColor[2]) &&
        (color[0] != fillColor[0] || color[1] != fillColor[1] || color[2] != fillColor[2])) {

        setPixel(x, y, fillColor);

        boundaryFill(x+1, y);
        boundaryFill(x-1, y);
        boundaryFill(x, y+1);
        boundaryFill(x, y-1);
    }
}

// Draw polygon
void drawPolygon() {
    glColor3fv(boundaryColor);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < n; i++) {
        glVertex2f(poly[i][0], poly[i][1]);
    }
    glEnd();
    glFlush();
}

// Mouse function
void mouse(int btn, int state, int x, int y) {
    if (btn == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        int xi = x;
        int yi = 500 - y; 
        boundaryFill(xi, yi);
    }
}

void init() {
    glClearColor(0, 0, 0, 1);
    gluOrtho2D(0, 500, 0, 500);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawPolygon();
}

int main(int argc, char** argv) {

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter polygon vertices (x y):\n";
    for (int i = 0; i < n; i++) {
        cin >> poly[i][0] >> poly[i][1];
    }

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Boundary Fill Polygon");

    init();
    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutMainLoop();

    return 0;
}
