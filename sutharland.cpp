#include <GL/glut.h>
#include <iostream>
using namespace std;


float x_min, y_min, x_max, y_max;


float lx1, ly1, lx2, ly2;

// Region codes
const int INSIDE = 0; // 0000
const int LEFT   = 1; // 0001
const int RIGHT  = 2; // 0010
const int BOTTOM = 4; // 0100
const int TOP    = 8; // 1000


int computeCode(float x, float y) {
    int code = INSIDE;
    if (x < x_min) code |= LEFT;
    else if (x > x_max) code |= RIGHT;
    if (y < y_min) code |= BOTTOM;
    else if (y > y_max) code |= TOP;
    return code;
}


bool cohenSutherlandClip(float &x1, float &y1, float &x2, float &y2) {
    int code1 = computeCode(x1, y1);
    int code2 = computeCode(x2, y2);
    bool accept = false;

    while (true) {
        if ((code1 | code2) == 0) { 
            accept = true;
            break;
        } else if (code1 & code2) { 
            break;
        } else {
            int code_out;
            float x, y;
            if (code1 != 0) code_out = code1;
            else code_out = code2;

            if (code_out & TOP) {
                x = x1 + (x2 - x1) * (y_max - y1) / (y2 - y1);
                y = y_max;
            } else if (code_out & BOTTOM) {
                x = x1 + (x2 - x1) * (y_min - y1) / (y2 - y1);
                y = y_min;
            } else if (code_out & RIGHT) {
                y = y1 + (y2 - y1) * (x_max - x1) / (x2 - x1);
                x = x_max;
            } else if (code_out & LEFT) {
                y = y1 + (y2 - y1) * (x_min - x1) / (x2 - x1);
                x = x_min;
            }

            if (code_out == code1) {
                x1 = x; y1 = y;
                code1 = computeCode(x1, y1);
            } else {
                x2 = x; y2 = y;
                code2 = computeCode(x2, y2);
            }
        }
    }
    return accept;
}


void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    
    glColor3f(0,1,0); 
    glBegin(GL_LINE_LOOP);
        glVertex2f(x_min, y_min);
        glVertex2f(x_max, y_min);
        glVertex2f(x_max, y_max);
        glVertex2f(x_min, y_max);
    glEnd();

    
    float cx1 = lx1, cy1 = ly1, cx2 = lx2, cy2 = ly2;
    if (cohenSutherlandClip(cx1, cy1, cx2, cy2)) {
        glColor3f(1,0,0); 
        glBegin(GL_LINES);
            glVertex2f(cx1, cy1);
            glVertex2f(cx2, cy2);
        glEnd();
    }
    

    glFlush();
}


void init() {
    glClearColor(0,0,0,1);
    gluOrtho2D(0, 500, 0, 500);
}


int main(int argc, char** argv) {
    cout << "Enter clipping window coordinates (x_min y_min x_max y_max): ";
    cin >> x_min >> y_min >> x_max >> y_max;

    cout << "Enter line coordinates (x1 y1 x2 y2): ";
    cin >> lx1 >> ly1 >> lx2 >> ly2;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(600,600);
    glutCreateWindow("Cohen–Sutherland Line Clipping");

    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
