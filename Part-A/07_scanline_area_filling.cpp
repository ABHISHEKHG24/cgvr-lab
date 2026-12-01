/*
 * Course: Computer Graphics & Virtual Reality Lab (CS373IA)
 * Program 07: Scan-Line Area Filling Algorithm
 * Date of Execution: 08/10/2026
 *
 * Compile: g++ 07_scanline_area_filling.cpp -lglut -lGLU -lGL -o 07_scanline_area_filling
 * Run:     ./07_scanline_area_filling
 */

#include <iostream>
#include <algorithm>
#include <GL/glut.h>

using namespace std;

const int MAX_VERTICES = 100;
int n;
float x[MAX_VERTICES], y[MAX_VERTICES];

void drawLine(float x1, float y1, float x2, float y2) {
    glColor3f(0.0f, 0.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glEnd();
    glFlush();
}

void edgeDetect(float x1, float y1, float x2, float y2, int scanline, float intx[], int& count) {
    if (y1 == y2) {
        return; // Ignore horizontal edges
    }
    if (y2 < y1) {
        swap(x1, x2);
        swap(y1, y2);
    }
    // Half-open interval [y1, y2) avoids double-counting vertices and prevents gaps
    if (scanline >= y1 && scanline < y2) {
        float xIntersect = x1 + (scanline - y1) * (x2 - x1) / (y2 - y1);
        if (count < MAX_VERTICES) {
            intx[count++] = xIntersect;
        }
    }
}

void scanFill(const float px[], const float py[]) {
    for (int s = 0; s <= 500; s++) {
        float intx[MAX_VERTICES];
        int count = 0;
        for (int i = 0; i < n; i++) {
            int j = (i + 1) % n;
            edgeDetect(px[i], py[i], px[j], py[j], s, intx, count);
        }
        sort(intx, intx + count);
        for (int i = 0; i + 1 < count; i += 2) {
            drawLine(intx[i], static_cast<float>(s), intx[i + 1], static_cast<float>(s));
        }
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.0f, 0.7f, 0.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < n; i++) {
        glVertex2f(x[i], y[i]);
    }
    glEnd();
    glFlush();
    scanFill(x, y);
}

void myInit() {
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 500.0, 0.0, 500.0);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    cout << "Enter the number of sides (3-" << MAX_VERTICES << "): ";
    cin >> n;
    if (n < 3 || n > MAX_VERTICES) {
        cout << "Invalid number of sides.\n";
        return 1;
    }
    cout << "Enter the coordinates of vertices (x y):\n";
    for (int i = 0; i < n; i++) {
        cin >> x[i] >> y[i];
    }

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_SINGLE);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Scan-Line Area Filling Algorithm");

    glutDisplayFunc(display);
    myInit();
    glutMainLoop();
    return 0;
}
/*
 * =========================================================================
 * HOW TO COMPILE, RUN & TEST (Program 07: Scan-Line Area Filling)
 * =========================================================================
 * 1. Open terminal inside the Part-A/ folder:
 *      Linux (Ubuntu):   g++ 07_scanline_area_filling.cpp -lglut -lGLU -lGL -o prog07 && ./prog07
 *      Windows (MinGW):  g++ 07_scanline_area_filling.cpp -lfreeglut -lglu32 -lopengl32 -o prog07.exe && prog07.exe
 *
 * 2. Sample Input (all x, y values must be between 0 and 500):
 *      Enter the number of sides (3-100): 4
 *      Enter the coordinates of vertices (x y):
 *      100 100
 *      400 100
 *      400 350
 *      100 350
 *
 *      (Another example — diamond shape: 4, then 250 100, 400 250, 250 400, 100 250)
 *
 * 3. Expected Output:
 *      A green polygon outline filled horizontally scanline-by-scanline in blue.
 * =========================================================================
 */
