/*
 * Course: Computer Graphics & Virtual Reality Lab (CS373IA)
 * Program 06: Approximate a 3D Sphere
 * Date of Execution: 01/10/2026
 *
 * Compile: g++ 06_approximate_3d_sphere.cpp -lglut -lGLU -lGL -o 06_approximate_3d_sphere
 * Run:     ./06_approximate_3d_sphere
 */

#include <cmath>
#include <GL/glut.h>

const double DEG_TO_RAD = 3.141592653589793 / 180.0;

void drawSphere() {
    float x, y, z;

    // Latitude bands using quad strips
    glColor3f(0.0f, 0.0f, 1.0f);
    for (int phi = -80; phi < 80; phi += 10) {
        double phir = DEG_TO_RAD * phi;
        double phir2 = DEG_TO_RAD * (phi + 10);

        glBegin(GL_QUAD_STRIP);
        for (int theta = -180; theta <= 180; theta += 10) {
            double thetar = DEG_TO_RAD * theta;

            x = static_cast<float>(sin(thetar) * cos(phir));
            y = static_cast<float>(cos(thetar) * cos(phir));
            z = static_cast<float>(sin(phir));
            glVertex3f(x, y, z);

            x = static_cast<float>(sin(thetar) * cos(phir2));
            y = static_cast<float>(cos(thetar) * cos(phir2));
            z = static_cast<float>(sin(phir2));
            glVertex3f(x, y, z);
        }
        glEnd();
    }

    // North and South pole caps using triangle fans
    glColor3f(1.0f, 0.0f, 0.0f);
    double c80 = DEG_TO_RAD * 80.0;

    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(0.0f, 0.0f, 1.0f);
    for (int theta = -180; theta <= 180; theta += 10) {
        double thetar = DEG_TO_RAD * theta;
        x = static_cast<float>(sin(thetar) * cos(c80));
        y = static_cast<float>(cos(thetar) * cos(c80));
        z = static_cast<float>(sin(c80));
        glVertex3f(x, y, z);
    }
    glEnd();

    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(0.0f, 0.0f, -1.0f);
    for (int theta = -180; theta <= 180; theta += 10) {
        double thetar = DEG_TO_RAD * theta;
        x = static_cast<float>(sin(thetar) * cos(c80));
        y = static_cast<float>(cos(thetar) * cos(c80));
        z = static_cast<float>(-sin(c80));
        glVertex3f(x, y, z);
    }
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glRotatef(60.0f, 1.0f, 1.0f, 0.0f);

    drawSphere();
    glFlush();
}

void myInit() {
    glEnable(GL_DEPTH_TEST);
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-1.5, 1.5, -1.5, 1.5, -2.0, 2.0);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_SINGLE | GLUT_DEPTH);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Approximate a 3D Sphere");

    glutDisplayFunc(display);
    myInit();
    glutMainLoop();
    return 0;
}
/*
 * =========================================================================
 * HOW TO COMPILE, RUN & TEST (Program 06: Approximate a 3D Sphere)
 * =========================================================================
 * 1. Open terminal inside the Part-A/ folder:
 *      Linux (Ubuntu):   g++ 06_approximate_3d_sphere.cpp -lglut -lGLU -lGL -o prog06 && ./prog06
 *      Windows (MinGW):  g++ 06_approximate_3d_sphere.cpp -lfreeglut -lglu32 -lopengl32 -o prog06.exe && prog06.exe
 *
 * 2. Sample Input:
 *      NO INPUT REQUIRED — program runs automatically.
 *
 * 3. Expected Output:
 *      A rotated 3D wireframe sphere with blue latitude quad strips and red polar triangle fans.
 * =========================================================================
 */
