/*
 * Course: Computer Graphics & Virtual Reality Lab (CS373IA)
 * Program 05: Create a 3D Sierpinski Gasket
 * Date of Execution: 01/10/2026
 *
 * Compile: g++ 05_3d_sierpinski_gasket.cpp -lglut -lGLU -lGL -o 05_3d_sierpinski_gasket
 * Run:     ./05_3d_sierpinski_gasket
 */

#include <iostream>
#include <GL/glut.h>

using namespace std;

typedef GLfloat Point3D[3];

int subdivisions = 3;
Point3D tetra[4] = {
    {   0.0f,    0.0f,  250.0f },
    {   0.0f,  250.0f, -250.0f },
    { 250.0f, -250.0f, -250.0f },
    {-250.0f, -250.0f, -250.0f }
};

void drawTriangle(const Point3D a, const Point3D b, const Point3D c) {
    glVertex3fv(a);
    glVertex3fv(b);
    glVertex3fv(c);
}

void drawTetrahedron(const Point3D a, const Point3D b, const Point3D c, const Point3D d) {
    glColor3f(1.0f, 0.0f, 0.0f);
    drawTriangle(a, b, c);
    glColor3f(0.0f, 1.0f, 0.0f);
    drawTriangle(a, b, d);
    glColor3f(0.0f, 0.0f, 1.0f);
    drawTriangle(a, c, d);
    glColor3f(1.0f, 1.0f, 0.0f);
    drawTriangle(b, c, d);
}

void divideTetrahedron(const Point3D a, const Point3D b, const Point3D c, const Point3D d, int depth) {
    if (depth > 0) {
        Point3D ab, ac, ad, bc, bd, cd;
        for (int j = 0; j < 3; j++) {
            ab[j] = (a[j] + b[j]) / 2.0f;
            ac[j] = (a[j] + c[j]) / 2.0f;
            ad[j] = (a[j] + d[j]) / 2.0f;
            bc[j] = (b[j] + c[j]) / 2.0f;
            bd[j] = (b[j] + d[j]) / 2.0f;
            cd[j] = (c[j] + d[j]) / 2.0f;
        }
        divideTetrahedron(a, ab, ac, ad, depth - 1);
        divideTetrahedron(ab, b, bc, bd, depth - 1);
        divideTetrahedron(ac, bc, c, cd, depth - 1);
        divideTetrahedron(ad, bd, cd, d, depth - 1);
    } else {
        drawTetrahedron(a, b, c, d);
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glBegin(GL_TRIANGLES);
    divideTetrahedron(tetra[0], tetra[1], tetra[2], tetra[3], subdivisions);
    glEnd();
    glFlush();
}

void myInit() {
    glEnable(GL_DEPTH_TEST);
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-250.0, 250.0, -250.0, 250.0, -250.0, 250.0);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    cout << "Enter the number of subdivisions: ";
    cin >> subdivisions;
    if (subdivisions < 0) {
        subdivisions = 0;
    }

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGBA | GLUT_SINGLE | GLUT_DEPTH);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("3D Sierpinski Gasket");

    glutDisplayFunc(display);
    myInit();
    glutMainLoop();
    return 0;
}
/*
 * =========================================================================
 * HOW TO COMPILE, RUN & TEST (Program 05: 3D Sierpinski Gasket)
 * =========================================================================
 * 1. Open terminal inside the Part-A/ folder:
 *      Linux (Ubuntu):   g++ 05_3d_sierpinski_gasket.cpp -lglut -lGLU -lGL -o prog05 && ./prog05
 *      Windows (MinGW):  g++ 05_3d_sierpinski_gasket.cpp -lfreeglut -lglu32 -lopengl32 -o prog05.exe && prog05.exe
 *
 * 2. Sample Input:
 *      Enter the number of subdivisions: 3
 *      (Try values from 1 to 5; higher values show finer detail.)
 *
 * 3. Expected Output:
 *      A 3D fractal tetrahedron (Sierpinski gasket) with red, green, blue, and yellow faces.
 * =========================================================================
 */
