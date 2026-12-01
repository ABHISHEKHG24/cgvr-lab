/*
 * Course: Computer Graphics & Virtual Reality Lab (CS373IA)
 * Program 11: House Rotation and Reflection
 * Date of Execution: 28/10/2026
 *
 * Compile: g++ 11_house_rotation_and_reflection.cpp -lglut -lGLU -lGL -o 11_house_rotation_and_reflection
 * Run:     ./11_house_rotation_and_reflection
 */

#include <iostream>
#include <cmath>
#include <GL/glut.h>

using namespace std;

const float PI = 3.14159265f;
float m, c, theta, xr, yr;

float house[11][2] = {
    { 100.0f, 100.0f },
    { 140.0f, 100.0f },
    { 140.0f, 150.0f },
    { 160.0f, 150.0f },
    { 160.0f, 100.0f },
    { 200.0f, 100.0f },
    { 200.0f, 200.0f },
    { 220.0f, 200.0f },
    { 150.0f, 300.0f },
    {  80.0f, 200.0f },
    { 100.0f, 200.0f }
};
const int NUM_VERTICES = 11;

void drawHouse() {
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < NUM_VERTICES; i++) {
        glVertex2fv(house[i]);
    }
    glEnd();
}

void displayRotation() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Original house (red)
    glColor3f(1.0f, 0.0f, 0.0f);
    drawHouse();

    // Rotated house about pivot (xr, yr) (blue)
    glPushMatrix();
    glTranslatef(xr, yr, 0.0f);
    glRotatef(theta, 0.0f, 0.0f, 1.0f);
    glTranslatef(-xr, -yr, 0.0f);

    glColor3f(0.0f, 0.0f, 1.0f);
    drawHouse();
    glPopMatrix();

    glFlush();
}

void displayReflection() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Original house (red)
    glColor3f(1.0f, 0.0f, 0.0f);
    drawHouse();

    // Reflection axis y = m*x + c (green)
    float x0 = -250.0f, x1 = 500.0f;
    float y0 = m * x0 + c;
    float y1 = m * x1 + c;

    glColor3f(0.0f, 0.7f, 0.0f);
    glBegin(GL_LINES);
    glVertex2f(x0, y0);
    glVertex2f(x1, y1);
    glEnd();

    // Reflected house (blue)
    float angleDeg = atan(m) * (180.0f / PI);
    glPushMatrix();
    glTranslatef(0.0f, c, 0.0f);
    glRotatef(angleDeg, 0.0f, 0.0f, 1.0f);
    glScalef(1.0f, -1.0f, 1.0f);
    glRotatef(-angleDeg, 0.0f, 0.0f, 1.0f);
    glTranslatef(0.0f, -c, 0.0f);

    glColor3f(0.0f, 0.0f, 1.0f);
    drawHouse();
    glPopMatrix();

    glFlush();
}

void myInit() {
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-250.0, 500.0, -250.0, 500.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char** argv) {
    int opt;
    cout << "Enter 1 for rotation and 2 for reflection: ";
    cin >> opt;

    if (opt == 1) {
        cout << "Enter angle (degrees), pivot xr, pivot yr: ";
        cin >> theta >> xr >> yr;
    } else if (opt == 2) {
        cout << "Enter slope m and y-intercept c (for y = mx + c): ";
        cin >> m >> c;
    } else {
        cout << "Invalid option.\n";
        return 1;
    }

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_SINGLE);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("House Rotation and Reflection");

    if (opt == 1) {
        glutDisplayFunc(displayRotation);
    } else {
        glutDisplayFunc(displayReflection);
    }

    myInit();
    glutMainLoop();
    return 0;
}
/*
 * =========================================================================
 * HOW TO COMPILE, RUN & TEST (Program 11: House Rotation and Reflection)
 * =========================================================================
 * 1. Open terminal inside the Part-A/ folder:
 *      Linux (Ubuntu):   g++ 11_house_rotation_and_reflection.cpp -lglut -lGLU -lGL -o prog11 && ./prog11
 *      Windows (MinGW):  g++ 11_house_rotation_and_reflection.cpp -lfreeglut -lglu32 -lopengl32 -o prog11.exe && prog11.exe
 *
 * 2. Sample Input:
 *      Option A (Rotation):
 *        Enter 1 for rotation and 2 for reflection: 1
 *        Enter angle (degrees), pivot xr, pivot yr: 45 150 150
 *
 *      Option B (Reflection about y = mx + c):
 *        Enter 1 for rotation and 2 for reflection: 2
 *        Enter slope m and y-intercept c (for y = mx + c): 1 0
 *
 * 3. Expected Output:
 *      - Red outline: original house.
 *      - Green line (Option 2 only): reflection axis y = mx + c.
 *      - Blue outline: rotated or reflected house.
 * =========================================================================
 */
