/*
 * Course: Computer Graphics & Virtual Reality Lab (CS373IA)
 * Program 09: Line Clipping - Liang-Barsky Algorithm
 * Date of Execution: 15/10/2026
 *
 * Compile: g++ 09_line_clipping_liang_barsky.cpp -lglut -lGLU -lGL -o 09_line_clipping_liang_barsky
 * Run:     ./09_line_clipping_liang_barsky
 */

#include <algorithm>
#include <GL/glut.h>

using namespace std;

float xmin = -100.0f, ymin = -100.0f, xmax = 100.0f, ymax = 100.0f;

bool clipTest(float p, float q, float& t1, float& t2) {
    if (p == 0.0f) {
        if (q < 0.0f) {
            return false;
        }
    } else {
        float r = q / p;
        if (p < 0.0f) {
            t1 = max(t1, r);
            if (r > t2) {
                return false;
            }
        } else {
            t2 = min(t2, r);
            if (r < t1) {
                return false;
            }
        }
    }
    return true;
}

void liangBarsky(float x0, float y0, float x1, float y1) {
    float dx = x1 - x0;
    float dy = y1 - y0;
    float t1 = 0.0f, t2 = 1.0f;

    if (clipTest(-dx, x0 - xmin, t1, t2) &&
        clipTest(dx, xmax - x0, t1, t2) &&
        clipTest(-dy, y0 - ymin, t1, t2) &&
        clipTest(dy, ymax - y0, t1, t2)) {

        if (t2 < 1.0f) {
            x1 = x0 + t2 * dx;
            y1 = y0 + t2 * dy;
        }
        if (t1 > 0.0f) {
            x0 = x0 + t1 * dx;
            y0 = y0 + t1 * dy;
        }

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
    liangBarsky(x0, y0, x1, y1);
    liangBarsky(x2, y2, x3, y3);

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
    glutCreateWindow("Liang-Barsky Line Clipping");

    glutDisplayFunc(display);
    myInit();
    glutMainLoop();
    return 0;
}
/*
 * =========================================================================
 * HOW TO COMPILE, RUN & TEST (Program 09: Liang-Barsky Line Clipping)
 * =========================================================================
 * 1. Open terminal inside the Part-A/ folder:
 *      Linux (Ubuntu):   g++ 09_line_clipping_liang_barsky.cpp -lglut -lGLU -lGL -o prog09 && ./prog09
 *      Windows (MinGW):  g++ 09_line_clipping_liang_barsky.cpp -lfreeglut -lglu32 -lopengl32 -o prog09.exe && prog09.exe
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
