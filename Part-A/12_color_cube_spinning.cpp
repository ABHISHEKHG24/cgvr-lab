/*
 * Course: Computer Graphics & Virtual Reality Lab (CS373IA)
 * Program 12: Color Cube Spinning
 * Date of Execution: 04/11/2026
 *
 * Compile: g++ 12_color_cube_spinning.cpp -lglut -lGLU -lGL -o 12_color_cube_spinning
 * Run:     ./12_color_cube_spinning
 */

#include <GL/glut.h>

float angleX = 0.0f, angleY = 0.0f, angleZ = 0.0f;

float vertices[8][3] = {
    { -1.0f, -1.0f, -1.0f },
    {  1.0f, -1.0f, -1.0f },
    {  1.0f,  1.0f, -1.0f },
    { -1.0f,  1.0f, -1.0f },
    { -1.0f,  1.0f,  1.0f },
    {  1.0f,  1.0f,  1.0f },
    {  1.0f, -1.0f,  1.0f },
    { -1.0f, -1.0f,  1.0f }
};

float colors[8][3] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 1.0f },
    { 0.0f, 1.0f, 0.0f },
    { 0.0f, 1.0f, 1.0f },
    { 1.0f, 0.0f, 0.0f },
    { 1.0f, 0.0f, 1.0f },
    { 1.0f, 1.0f, 0.0f },
    { 1.0f, 1.0f, 1.0f }
};

GLubyte elementIndices[24] = {
    0, 1, 2, 3, // Back face
    0, 1, 6, 7, // Bottom face
    3, 4, 5, 2, // Top face
    0, 3, 4, 7, // Left face
    2, 5, 6, 1, // Right face
    7, 4, 5, 6  // Front face
};

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(0.0f, 0.0f, -4.0f);
    glRotatef(angleX, 1.0f, 0.0f, 0.0f);
    glRotatef(angleY, 0.0f, 1.0f, 0.0f);
    glRotatef(angleZ, 0.0f, 0.0f, 1.0f);

    glDrawElements(GL_QUADS, 24, GL_UNSIGNED_BYTE, elementIndices);

    glutSwapBuffers();
}

void idle() {
    angleX += 0.1f;
    angleY += 0.2f;
    angleZ += 0.3f;
    if (angleX >= 360.0f) angleX -= 360.0f;
    if (angleY >= 360.0f) angleY -= 360.0f;
    if (angleZ >= 360.0f) angleZ -= 360.0f;
    glutPostRedisplay();
}

void myInit() {
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, 1.0, 0.1, 10.0);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Color Cube Spinning");

    glutDisplayFunc(display);
    glutIdleFunc(idle);

    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_COLOR_ARRAY);
    glVertexPointer(3, GL_FLOAT, 3 * sizeof(float), vertices);
    glColorPointer(3, GL_FLOAT, 3 * sizeof(float), colors);

    myInit();
    glutMainLoop();
    return 0;
}
/*
 * =========================================================================
 * HOW TO COMPILE, RUN & TEST (Program 12: Color Cube Spinning)
 * =========================================================================
 * 1. Open terminal inside the Part-A/ folder:
 *      Linux (Ubuntu):   g++ 12_color_cube_spinning.cpp -lglut -lGLU -lGL -o prog12 && ./prog12
 *      Windows (MinGW):  g++ 12_color_cube_spinning.cpp -lfreeglut -lglu32 -lopengl32 -o prog12.exe && prog12.exe
 *
 * 2. Sample Input:
 *      NO INPUT REQUIRED — program runs automatically.
 *
 * 3. Expected Output:
 *      A 3D color-interpolated cube spinning smoothly about the X, Y, and Z axes.
 * =========================================================================
 */
