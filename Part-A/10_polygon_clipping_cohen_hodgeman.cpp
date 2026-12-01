/*
 * Course: Computer Graphics & Virtual Reality Lab (CS373IA)
 * Program 10: Polygon Clipping - Cohen-Hodgeman (Sutherland-Hodgman) Algorithm
 * Date of Execution: 21/10/2026
 *
 * Compile: g++ 10_polygon_clipping_cohen_hodgeman.cpp -lglut -lGLU -lGL -o 10_polygon_clipping_cohen_hodgeman
 * Run:     ./10_polygon_clipping_cohen_hodgeman
 */

#include <algorithm>
#include <GL/glut.h>

using namespace std;

const int MAX_POINTS = 50;
float xmin = -100.0f, ymin = -100.0f, xmax = 100.0f, ymax = 100.0f;

struct Point {
    float x, y;
};

void drawPoly(const Point p[], int n) {
    if (n <= 0) {
        return;
    }
    glLineWidth(2.5f);
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glBegin(GL_POLYGON);
    for (int i = 0; i < n; i++) {
        glVertex2f(p[i].x, p[i].y);
    }
    glEnd();
}

enum Edge { LEFT = 0, TOP = 1, RIGHT = 2, BOTTOM = 3 };

bool insideVertex(Point p, Edge edge) {
    switch (edge) {
        case LEFT:   return p.x >= xmin;
        case RIGHT:  return p.x <= xmax;
        case BOTTOM: return p.y >= ymin;
        case TOP:    return p.y <= ymax;
    }
    return false;
}

Point getIntersection(Point s, Point p, Edge edge) {
    switch (edge) {
        case LEFT:
            return { xmin, s.y + (p.y - s.y) * (xmin - s.x) / (p.x - s.x) };
        case RIGHT:
            return { xmax, s.y + (p.y - s.y) * (xmax - s.x) / (p.x - s.x) };
        case BOTTOM:
            return { s.x + (p.x - s.x) * (ymin - s.y) / (p.y - s.y), ymin };
        case TOP:
            return { s.x + (p.x - s.x) * (ymax - s.y) / (p.y - s.y), ymax };
    }
    return { 0.0f, 0.0f };
}

void polygonClip(const Point pts[], int n) {
    Point inp[MAX_POINTS], outp[MAX_POINTS];
    copy(pts, pts + n, inp);
    int inn = n;
    int outn = 0;

    for (int i = 0; i < 4; i++) {
        if (inn == 0) {
            outn = 0;
            break;
        }
        Edge edge = static_cast<Edge>(i);
        outn = 0;
        Point s = inp[inn - 1];

        for (int j = 0; j < inn; j++) {
            Point p = inp[j];
            if (insideVertex(p, edge)) {
                if (insideVertex(s, edge)) {
                    outp[outn++] = p;
                } else {
                    outp[outn++] = getIntersection(s, p, edge);
                    outp[outn++] = p;
                }
            } else if (insideVertex(s, edge)) {
                outp[outn++] = getIntersection(s, p, edge);
            }
            s = p;
        }
        copy(outp, outp + outn, inp);
        inn = outn;
    }

    glColor3f(0.0f, 0.0f, 1.0f);
    drawPoly(outp, outn);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    Point inp[] = {
        { -120.0f, -120.0f },
        {  160.0f,   80.0f },
        {   60.0f,   30.0f },
        {   90.0f,  120.0f }
    };

    // Original unclipped polygon (red)
    glColor3f(1.0f, 0.0f, 0.0f);
    drawPoly(inp, 4);

    // Clipping window (green)
    glColor3f(0.0f, 0.7f, 0.0f);
    glLineWidth(1.5f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(xmin, ymin);
    glVertex2f(xmax, ymin);
    glVertex2f(xmax, ymax);
    glVertex2f(xmin, ymax);
    glEnd();

    // Clipped polygon (blue)
    polygonClip(inp, 4);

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
    glutCreateWindow("Cohen-Hodgeman Polygon Clipping");

    glutDisplayFunc(display);
    myInit();
    glutMainLoop();
    return 0;
}
/*
 * =========================================================================
 * HOW TO COMPILE, RUN & TEST (Program 10: Cohen-Hodgeman Polygon Clipping)
 * =========================================================================
 * 1. Open terminal inside the Part-A/ folder:
 *      Linux (Ubuntu):   g++ 10_polygon_clipping_cohen_hodgeman.cpp -lglut -lGLU -lGL -o prog10 && ./prog10
 *      Windows (MinGW):  g++ 10_polygon_clipping_cohen_hodgeman.cpp -lfreeglut -lglu32 -lopengl32 -o prog10.exe && prog10.exe
 *
 * 2. Sample Input:
 *      NO INPUT REQUIRED — uses predefined test polygon and clipping window (-100 to 100).
 *
 * 3. Expected Output:
 *      - Green box: clipping window.
 *      - Red outline: original polygon extending outside the window.
 *      - Blue outline: polygon clipped cleanly to the green window.
 * =========================================================================
 */
