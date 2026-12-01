/*
 * Course: Computer Graphics & Virtual Reality Lab (CS373IA)
 * Program 08: Line Clipping - Cohen-Sutherland Algorithm
 * Date of Execution: 08/10/2026
 *
 * Compile: g++ 08_line_clipping_cohen_sutherland.cpp -lglut -lGLU -lGL -o 08_line_clipping_cohen_sutherland
 * Run:     ./08_line_clipping_cohen_sutherland
 */

#include <GL/glut.h>

typedef int Outcode;

float xmin = -100.0f, ymin = -100.0f, xmax = 100.0f, ymax = 100.0f;

const int LEFT   = 8;
const int RIGHT  = 4;
const int BOTTOM = 2;
const int TOP    = 1;

Outcode computeOutcode(float x, float y) {
    Outcode code = 0;
    if (y > ymax)
        code |= TOP;
    else if (y < ymin)
        code |= BOTTOM;

    if (x > xmax)
        code |= RIGHT;
    else if (x < xmin)
        code |= LEFT;

    return code;
}

void cohenSutherland(float x0, float y0, float x1, float y1) {
    Outcode out0 = computeOutcode(x0, y0);
    Outcode out1 = computeOutcode(x1, y1);
    bool accept = false;

    while (true) {
        if (!(out0 | out1)) {
            accept = true;
            break;
        } else if (out0 & out1) {
            break;
        } else {
            float x = 0.0f, y = 0.0f;
            Outcode out = out0 ? out0 : out1;

            if (out & TOP) {
                x = x0 + (x1 - x0) * (ymax - y0) / (y1 - y0);
                y = ymax;
            } else if (out & BOTTOM) {
                x = x0 + (x1 - x0) * (ymin - y0) / (y1 - y0);
                y = ymin;
            } else if (out & RIGHT) {
                y = y0 + (y1 - y0) * (xmax - x0) / (x1 - x0);
                x = xmax;
            } else if (out & LEFT) {
                y = y0 + (y1 - y0) * (xmin - x0) / (x1 - x0);
                x = xmin;
            }

            if (out == out0) {
                x0 = x;
                y0 = y;
                out0 = computeOutcode(x0, y0);
            } else {
                x1 = x;
                y1 = y;
                out1 = computeOutcode(x1, y1);
            }
        }
    }

    if (accept) {
        glColor3f(0.0f, 0.0f, 1.0f);
        glLineWidth(2.5f);
        glBegin(GL_LINES);
        glVertex2f(x0, y0);
        glVertex2f(x1, y1);
        glEnd();
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    float x0 = -120.0f, y0 = -120.0f, x1 = 160.0f, y1 = 80.0f;
    float x2 = 60.0f,   y2 = 30.0f,   x3 = 90.0f,  y3 = 120.0f;

    // Original unclipped lines (red)
    glColor3f(1.0f, 0.0f, 0.0f);
    glLineWidth(1.5f);
    glBegin(GL_LINES);
    glVertex2f(x0, y0);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glVertex2f(x3, y3);
    glEnd();

    // Clipping window (green)
    glColor3f(0.0f, 0.7f, 0.0f);
    glLineWidth(1.5f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(xmin, ymin);
    glVertex2f(xmax, ymin);
    glVertex2f(xmax, ymax);
    glVertex2f(xmin, ymax);
    glEnd();

    // Clipped lines (blue)
    cohenSutherland(x0, y0, x1, y1);
    cohenSutherland(x2, y2, x3, y3);

    glFlush();
}

void myInit() {
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-250.0, 250.0, -250.0, 250.0);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_SINGLE);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Cohen-Sutherland Line Clipping");

    glutDisplayFunc(display);
    myInit();
    glutMainLoop();
    return 0;
}
/*
 * =========================================================================
 * HOW TO COMPILE, RUN & TEST (Program 08: Cohen-Sutherland Line Clipping)
 * =========================================================================
 * 1. Open terminal inside the Part-A/ folder:
 *      Linux (Ubuntu):   g++ 08_line_clipping_cohen_sutherland.cpp -lglut -lGLU -lGL -o prog08 && ./prog08
 *      Windows (MinGW):  g++ 08_line_clipping_cohen_sutherland.cpp -lfreeglut -lglu32 -lopengl32 -o prog08.exe && prog08.exe
 *
 * 2. Sample Input:
 *      NO INPUT REQUIRED — uses predefined test lines and clipping window (-100 to 100).
 *
 * 3. Expected Output:
 *      - Green box: clipping window.
 *      - Red lines: original unclipped line segments outside the box.
 *      - Blue lines: clipped line segments inside the green box.
 * =========================================================================
 */
