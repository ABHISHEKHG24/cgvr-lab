/*
 * Course: Computer Graphics & Virtual Reality Lab (CS373IA)
 * Program 03: Rectangle Spin (Double Buffer)
 * Date of Execution: 24/09/2026
 *
 * Compile: g++ 03_rectangle_spin_double_buffer.cpp -lglut -lGLU -lGL -o 03_rectangle_spin_double_buffer
 * Run:     ./03_rectangle_spin_double_buffer
 */

#include <GL/glut.h>

int spinWin;
float spinAngle = 0.0f;

void drawRectangle() {
    glBegin(GL_POLYGON);
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex2f(-150.0f, -150.0f);
    glColor3f(0.0f, 1.0f, 0.0f);
    glVertex2f(-150.0f, 150.0f);
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex2f(150.0f, 150.0f);
    glColor3f(1.0f, 1.0f, 0.0f);
    glVertex2f(150.0f, -150.0f);
    glEnd();
}

void displayStatic() {
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    drawRectangle();
    glutSwapBuffers();
}

void displaySpin() {
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glRotatef(spinAngle, 0.0f, 0.0f, 1.0f);
    drawRectangle();
    glutSwapBuffers();
}

void idle() {
    spinAngle += 0.1f;
    if (spinAngle >= 360.0f) {
        spinAngle -= 360.0f;
    }
    glutSetWindow(spinWin);
    glutPostRedisplay();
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
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);
    glutInitWindowSize(500, 500);

    glutInitWindowPosition(100, 100);
    glutCreateWindow("Static Rectangle");
    glutDisplayFunc(displayStatic);
    myInit();

    glutInitWindowPosition(650, 100);
    spinWin = glutCreateWindow("Spinning Rectangle (Double Buffer)");
    glutDisplayFunc(displaySpin);
    glutIdleFunc(idle);
    myInit();

    glutMainLoop();
    return 0;
}
/*
 * =========================================================================
 * HOW TO COMPILE, RUN & TEST (Program 03: Rectangle Spin - Double Buffer)
 * =========================================================================
 * 1. Open terminal inside the Part-A/ folder:
 *      Linux (Ubuntu):   g++ 03_rectangle_spin_double_buffer.cpp -lglut -lGLU -lGL -o prog03 && ./prog03
 *      Windows (MinGW):  g++ 03_rectangle_spin_double_buffer.cpp -lfreeglut -lglu32 -lopengl32 -o prog03.exe && prog03.exe
 *
 * 2. Sample Input:
 *      NO INPUT REQUIRED — program runs automatically.
 *
 * 3. Expected Output:
 *      Two windows open side-by-side:
 *        - "Static Rectangle": a stationary multi-colored square.
 *        - "Spinning Rectangle (Double Buffer)": the same square rotating smoothly.
 * =========================================================================
 */
