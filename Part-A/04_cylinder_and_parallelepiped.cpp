/*
 * Course: Computer Graphics & Virtual Reality Lab (CS373IA)
 * Program 04: Display Cylinder and Parallelepiped
 * Date of Execution: 24/09/2026
 *
 * Compile: g++ 04_cylinder_and_parallelepiped.cpp -lglut -lGLU -lGL -o 04_cylinder_and_parallelepiped
 * Run:     ./04_cylinder_and_parallelepiped
 */

#include <cmath>
#include <GL/glut.h>

const float PI = 3.14159265f;

void drawCircle(int xc, int yc, int r) {
    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_POINTS);
    for (float t = 0.0f; t < 2.0f * PI; t += 0.01f) {
        float x = xc + r * cos(t);
        float y = yc + r * sin(t);
        glVertex2f(x, y);
    }
    glEnd();
}

void drawCylinder() {
    int xc = 250, yc = 150, r = 60;
    int height = 200;
    for (int i = 0; i < height; i += 3) {
        drawCircle(xc, yc + i, r);
    }
}

void drawRectangle(int x1, int x2, int y1, int y2) {
    glColor3f(0.0f, 0.0f, 1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2i(x1, y1);
    glVertex2i(x2, y1);
    glVertex2i(x2, y2);
    glVertex2i(x1, y2);
    glEnd();
}

void drawParallelepiped() {
    int x1 = 100, x2 = 300, y1 = 100, y2 = 300;
    int depth = 100;
    for (int i = 0; i < depth; i += 2) {
        drawRectangle(x1 + i, x2 + i, y1 + i, y2 + i);
    }
}

void displayCylinder() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawCylinder();
    glFlush();
}

void displayParallelepiped() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawParallelepiped();
    glFlush();
}

void myInit() {
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 500.0, 0.0, 500.0);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_SINGLE);
    glutInitWindowSize(500, 500);

    glutInitWindowPosition(100, 100);
    glutCreateWindow("Cylinder");
    glutDisplayFunc(displayCylinder);
    myInit();

    glutInitWindowPosition(650, 100);
    glutCreateWindow("Parallelepiped");
    glutDisplayFunc(displayParallelepiped);
    myInit();

    glutMainLoop();
    return 0;
}
/*
 * =========================================================================
 * HOW TO COMPILE, RUN & TEST (Program 04: Cylinder and Parallelepiped)
 * =========================================================================
 * 1. Open terminal inside the Part-A/ folder:
 *      Linux (Ubuntu):   g++ 04_cylinder_and_parallelepiped.cpp -lglut -lGLU -lGL -o prog04 && ./prog04
 *      Windows (MinGW):  g++ 04_cylinder_and_parallelepiped.cpp -lfreeglut -lglu32 -lopengl32 -o prog04.exe && prog04.exe
 *
 * 2. Sample Input:
 *      NO INPUT REQUIRED — program runs automatically.
 *
 * 3. Expected Output:
 *      Two windows open side-by-side:
 *        - "Cylinder": a red vertical cylinder made of stacked circles.
 *        - "Parallelepiped": a blue 3D-like parallelepiped made of stacked rectangles.
 * =========================================================================
 */
