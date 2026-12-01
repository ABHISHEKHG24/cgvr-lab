/*
 * Course: Computer Graphics & Virtual Reality Lab (CS373IA)
 * Program 01: Bresenham's Line Drawing
 * Date of Execution: 10/09/2026
 *
 * Compile: g++ 01_bresenham_line_drawing.cpp -lglut -lGLU -lGL -o 01_bresenham_line_drawing
 * Run:     ./01_bresenham_line_drawing
 */

#include <iostream>
#include <cmath>
#include <GL/glut.h>

using namespace std;

int xc1, xc2, yc1, yc2;

void drawPixel(int x, int y) {
    glColor3f(0.0f, 0.0f, 1.0f);
    glPointSize(5.0f);
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}

void drawLine() {
    int dx = abs(xc2 - xc1);
    int dy = abs(yc2 - yc1);

    int incx = (xc1 <= xc2) ? 1 : -1;
    int incy = (yc1 <= yc2) ? 1 : -1;

    int x = xc1, y = yc1;
    if (dx > dy) {
        int p = 2 * dy - dx;
        int inc1 = 2 * (dy - dx);
        int inc2 = 2 * dy;
        for (int i = 0; i <= dx; i++) {
            drawPixel(x, y);
            if (p > 0) {
                y += incy;
                p += inc1;
            } else {
                p += inc2;
            }
            x += incx;
        }
    } else {
        int p = 2 * dx - dy;
        int inc1 = 2 * (dx - dy);
        int inc2 = 2 * dx;
        for (int i = 0; i <= dy; i++) {
            drawPixel(x, y);
            if (p > 0) {
                x += incx;
                p += inc1;
            } else {
                p += inc2;
            }
            y += incy;
        }
    }
    glFlush();
}

void mouse(int button, int state, int x, int y) {
    static bool flag = false;
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        if (!flag) {
            xc1 = x - 250;
            yc1 = 250 - y;
            cout << "x1, y1 : " << xc1 << " " << yc1 << "\n";
        } else {
            xc2 = x - 250;
            yc2 = 250 - y;
            cout << "x2, y2 : " << xc2 << " " << yc2 << "\n";
            drawLine();
        }
        flag = !flag;
    }
}

void displayKeyboard() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawLine();
}

void displayMouse() {
    glClear(GL_COLOR_BUFFER_BIT);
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
    int choice;
    cout << "Enter 1 for keyboard and 2 for mouse: ";
    cin >> choice;
    if (choice == 1) {
        cout << "Enter x1: ";
        cin >> xc1;
        cout << "Enter y1: ";
        cin >> yc1;
        cout << "Enter x2: ";
        cin >> xc2;
        cout << "Enter y2: ";
        cin >> yc2;
    }

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_SINGLE);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Bresenham's Line Drawing");

    if (choice == 2) {
        glutMouseFunc(mouse);
        glutDisplayFunc(displayMouse);
    } else {
        glutDisplayFunc(displayKeyboard);
    }

    myInit();
    glutMainLoop();
    return 0;
}
/*
 * =========================================================================
 * HOW TO COMPILE, RUN & TEST (Program 01: Bresenham's Line Drawing)
 * =========================================================================
 * 1. Open terminal inside the Part-A/ folder:
 *      Linux (Ubuntu):   g++ 01_bresenham_line_drawing.cpp -lglut -lGLU -lGL -o prog01 && ./prog01
 *      Windows (MinGW):  g++ 01_bresenham_line_drawing.cpp -lfreeglut -lglu32 -lopengl32 -o prog01.exe && prog01.exe
 *
 * 2. Sample Input:
 *      Option A (Keyboard):
 *        Enter 1 for keyboard and 2 for mouse: 1
 *        Enter x1: -100
 *        Enter y1: -50
 *        Enter x2: 150
 *        Enter y2: 120
 *
 *      Option B (Mouse):
 *        Enter 1 for keyboard and 2 for mouse: 2
 *        Then left-click two points anywhere inside the white window.
 *
 * 3. Expected Output:
 *      A blue dotted/pixel line drawn between (x1, y1) and (x2, y2) on a white background.
 * =========================================================================
 */
