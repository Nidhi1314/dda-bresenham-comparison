
#include <GL/glut.h>
#include <iostream>
#include <cmath>

using namespace std;

int x1_dda, y1_dda, x2_dda, y2_dda;
int x1_bres, y1_bres, x2_bres, y2_bres;
const int SCALE = 5; // Change this value to scale up lines

// Function to draw a pixel
void setPixel(GLint x, GLint y) {
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}

// DDA Line Drawing Algorithm
void drawLineDDA(int x1, int y1, int x2, int y2) {
    glColor3f(1.0, 0.0, 0.0); // Red color for DDA line

    // Scale coordinates
    x1 *= SCALE;
    y1 *= SCALE;
    x2 *= SCALE;
    y2 *= SCALE;

    int dx = x2 - x1;
    int dy = y2 - y1;
    int steps;
    float x_inc, y_inc, x = x1, y = y1;

    if (abs(dx) > abs(dy)) {
        steps = abs(dx);
    } else {
        steps = abs(dy);
    }

    x_inc = (float)dx / (float)steps;
    y_inc = (float)dy / (float)steps;

    setPixel(round(x), round(y));

    for (int k = 0; k < steps; k++) {
        x += x_inc;
        y += y_inc;
        setPixel(round(x), round(y));
    }
}

// Bresenham's Line Drawing Algorithm
void drawLineBresenham(int x1, int y1, int x2, int y2) {
    glColor3f(0.0, 0.0, 1.0); // Blue color for Bresenham's line

    // Scale coordinates
    x1 *= SCALE;
    y1 *= SCALE;
    x2 *= SCALE;
    y2 *= SCALE;

    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int p = 2 * dy - dx;
    int two_dy = 2 * dy;
    int two_dy_minus_dx = 2 * (dy - dx);
    int x, y;

    // Determine start and end points
    if (x1 > x2) {
        x = x2;
        y = y2;
        x2 = x1;
    } else {
        x = x1;
        y = y1;
    }
    
    setPixel(x, y);

    while (x < x2) {
        x++;
        if (p < 0) {
            p += two_dy;
        } else {
            y++;
            p += two_dy_minus_dx;
        }
        setPixel(x, y);
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw lines for comparison
    drawLineDDA(x1_dda, y1_dda, x2_dda, y2_dda);
    drawLineBresenham(x1_bres, y1_bres, x2_bres, y2_bres);

    glFlush();
}

void init() {
    glClearColor(0.0, 0.0, 0.0, 0.0); // Black background
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 500, 0, 500); // 500x500 window
}

int main(int argc, char** argv) {
    // DDA input
    cout << "Enter the starting coordinates for DDA (x1 y1): ";
    cin >> x1_dda >> y1_dda;
    cout << "Enter the ending coordinates for DDA (x2 y2): ";
    cin >> x2_dda >> y2_dda;

    // Bresenham's input
    cout << "\nEnter the starting coordinates for Bresenham's (x1 y1): ";
    cin >> x1_bres >> y1_bres;
    cout << "Enter the ending coordinates for Bresenham's (x2 y2): ";
    cin >> x2_bres >> y2_bres;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("DDA vs Bresenham's Line Algorithms");

    cout << "Graphics window opened!: red->DDA, blue->Bresenham's" << endl;

    init();
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}