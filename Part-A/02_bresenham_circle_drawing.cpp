/*
 * Course: Computer Graphics & Virtual Reality Lab (CS373IA)
 * Program 02: Bresenham's Circle Drawing
 * Date of Execution: 17/09/2026
 *
 * Compile: g++ 02_bresenham_circle_drawing.cpp -lglut -lGLU -lGL -o 02_bresenham_circle_drawing
 * Run:     ./02_bresenham_circle_drawing
 */

#include <iostream>
#include <cmath>
#include <GL/glut.h>

using namespace std;

int xc, yc, r;

void draw8Pixel(int cx, int cy, int x, int y) {
    glColor3f(0.0f, 0.7f, 0.0f);
    glPointSize(3.0f);
    glBegin(GL_POINTS);
    glVertex2i(cx + x, cy + y);
    glVertex2i(cx - x, cy + y);
    glVertex2i(cx + x, cy - y);
    glVertex2i(cx - x, cy - y);
    glVertex2i(cx + y, cy + x);
    glVertex2i(cx - y, cy + x);
    glVertex2i(cx + y, cy - x);
    glVertex2i(cx - y, cy - x);
    glEnd();
}

void drawCircle() {
    int d = 3 - 2 * r;
    int x = 0, y = r;
    while (x <= y) {
        draw8Pixel(xc, yc, x, y);
        if (d < 0) {
            d += 4 * x + 6;
        } else {
            d += 4 * (x - y) + 10;
            y--;
        }
        x++;
    }
    glFlush();
}

void mouse(int button, int state, int x, int y) {
    static bool flag = false;
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        if (!flag) {
            xc = x - 250;
            yc = 250 - y;
            cout << "xc, yc : " << xc << " " << yc << "\n";
        } else {
            int xb = x - 250;
            int yb = 250 - y;
            r = static_cast<int>(round(hypot(xb - xc, yb - yc)));
            cout << "xb, yb : " << xb << " " << yb << " (r = " << r << ")\n";
            drawCircle();
        }
        flag = !flag;
    }
}

void displayKeyboard() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawCircle();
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
        cout << "Enter xc: ";
        cin >> xc;
        cout << "Enter yc: ";
        cin >> yc;
        cout << "Enter r: ";
        cin >> r;
    }

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_SINGLE);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Bresenham's Circle Drawing");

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
 * HOW TO COMPILE, RUN & TEST (Program 02: Bresenham's Circle Drawing)
 * =========================================================================
 * 1. Open terminal inside the Part-A/ folder:
 *      Linux (Ubuntu):   g++ 02_bresenham_circle_drawing.cpp -lglut -lGLU -lGL -o prog02 && ./prog02
 *      Windows (MinGW):  g++ 02_bresenham_circle_drawing.cpp -lfreeglut -lglu32 -lopengl32 -o prog02.exe && prog02.exe
 *
 * 2. Sample Input:
 *      Option A (Keyboard):
 *        Enter 1 for keyboard and 2 for mouse: 1
 *        Enter xc: 0
 *        Enter yc: 0
 *        Enter r: 100
 *
 *      Option B (Mouse):
 *        Enter 1 for keyboard and 2 for mouse: 2
 *        Left-click once for the center, then left-click a second point for the radius.
 *
 * 3. Expected Output:
 *      A green circle centered at (xc, yc) with radius r on a white background.
 * =========================================================================
 */
