#include <GL/glut.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define PI 3.14159265358979

// ==================== Globals ====================

int W = 1350, H = 750;
int isDay = 1, isRaining = 0, isAnimating = 1;

// Sun/Moon
float sunAngle = 0.0;

// Clouds
float cldX[3] = {100, 520, 950};
float cldSpd[3] = {0.35, 0.25, 0.42};
float cldY[3] = {620, 590, 640};
float cldSz[3] = {1.0, 0.85, 1.1};

// Birds
float brdX = -80, brdY = 600;

// Airplane
float planeX = -200;

// Vehicles
float car1X = -120;    // left to right
float car2X = 1400;    // right to left
float busX = -250;     // left to right
float car3X = 1500;    // right to left

// Pedestrians
float ped1X = 50, ped2X = 400;
int ped1Dir = 1, ped2Dir = -1;
int pedFrame = 0;

// Traffic light
int trafficState = 0;  // 0=green, 1=yellow, 2=red
int trafficTimer = 0;

// Rain
float rain[200][2];

// Stars
float starX[60], starY[60], starB[60];

// Fireflies
float ffX[15], ffY[15], ffB[15];
float ffPhase = 0;

// Wave
float waveOff = 0;

// ==================== Utilities ====================

void circle(float cx, float cy, float r, int s) {
    glBegin(GL_POLYGON);
    for (int i = 0; i < s; i++) {
        float a = 2 * PI * i / s;
        glVertex2f(cx + r * cos(a), cy + r * sin(a));
    }
    glEnd();
}

void ellipse(float cx, float cy, float rx, float ry, int s) {
    glBegin(GL_POLYGON);
    for (int i = 0; i < s; i++) {
        float a = 2 * PI * i / s;
        glVertex2f(cx + rx * cos(a), cy + ry * sin(a));
    }
    glEnd();
}

void quad(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4) {
    glBegin(GL_QUADS);
    glVertex2f(x1, y1); glVertex2f(x2, y2);
    glVertex2f(x3, y3); glVertex2f(x4, y4);
    glEnd();
}

void text(float x, float y, const char* t, void* f) {
    glRasterPos2f(x, y);
    for (int i = 0; t[i]; i++) glutBitmapCharacter(f, t[i]);
}

void initStars() {
    for (int i = 0; i < 60; i++) {
        starX[i] = rand() % W;
        starY[i] = 400 + rand() % 340;
        starB[i] = 0.3 + (rand() % 70) / 100.0;
    }
}

void initRain() {
    for (int i = 0; i < 200; i++) {
        rain[i][0] = rand() % W;
        rain[i][1] = rand() % H;
    }
}

void initFF() {
    for (int i = 0; i < 15; i++) {
        ffX[i] = 50 + rand() % (W - 100);
        ffY[i] = 200 + rand() % 200;
        ffB[i] = (rand() % 100) / 100.0;
    }
}

// ==================== SKY ====================

void drawSky() {
    glBegin(GL_QUADS);
    if (isDay) {
        glColor3f(0.28, 0.58, 0.88);
        glVertex2f(0, H); glVertex2f(W, H);
        glColor3f(0.68, 0.85, 0.96);
        glVertex2f(W, 300); glVertex2f(0, 300);
    } else {
        glColor3f(0.02, 0.02, 0.10);
        glVertex2f(0, H); glVertex2f(W, H);
        glColor3f(0.08, 0.05, 0.22);
        glVertex2f(W, 300); glVertex2f(0, 300);
    }
    glEnd();
}

// ==================== SUN ====================

void drawSun() {
    if (!isDay) return;
    float cx = 1100, cy = 620;
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(1, 0.92, 0.4, 0.10);
    circle(cx, cy, 78, 60);
    glColor4f(1, 0.90, 0.3, 0.18);
    circle(cx, cy, 58, 60);
    glDisable(GL_BLEND);

    glColor3f(1, 0.88, 0.15);
    circle(cx, cy, 40, 60);
    glColor3f(1, 0.95, 0.55);
    circle(cx, cy, 28, 60);

    glColor3f(1, 0.90, 0.20);
    glLineWidth(2.5);
    for (int i = 0; i < 16; i++) {
        float a = (sunAngle + i * 22.5) * PI / 180;
        glBegin(GL_LINES);
        glVertex2f(cx + 44 * cos(a), cy + 44 * sin(a));
        glVertex2f(cx + 64 * cos(a), cy + 64 * sin(a));
        glEnd();
    }
}

// ==================== MOON & STARS ====================

void drawMoon() {
    if (isDay) return;
    float cx = 180, cy = 640;
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.85, 0.85, 1, 0.10);
    circle(cx, cy, 52, 60);
    glColor4f(0.85, 0.85, 1, 0.16);
    circle(cx, cy, 40, 60);
    glDisable(GL_BLEND);

    glColor3f(0.95, 0.95, 0.85);
    circle(cx, cy, 30, 60);
    glColor3f(0.03, 0.03, 0.12);
    circle(cx + 11, cy + 7, 24, 60);
}

void drawStars() {
    if (isDay) return;
    for (int i = 0; i < 60; i++) {
        float b = starB[i];
        glColor3f(b, b, b * 0.85);
        float s = 1.5 + (i % 3);
        glBegin(GL_POLYGON);
        glVertex2f(starX[i], starY[i] + s);
        glVertex2f(starX[i] + s * 0.35, starY[i] + s * 0.35);
        glVertex2f(starX[i] + s, starY[i]);
        glVertex2f(starX[i] + s * 0.35, starY[i] - s * 0.35);
        glVertex2f(starX[i], starY[i] - s);
        glVertex2f(starX[i] - s * 0.35, starY[i] - s * 0.35);
        glVertex2f(starX[i] - s, starY[i]);
        glVertex2f(starX[i] - s * 0.35, starY[i] + s * 0.35);
        glEnd();
    }
}

// ==================== CLOUDS ====================

void drawOneCloud(float x, float y, float sz) {
    if (isDay) {
        glColor3f(0.80, 0.84, 0.88);
        ellipse(x + 3, y - 4, 46 * sz, 17 * sz, 40);
        glColor3f(1, 1, 1);
    } else {
        glColor3f(0.16, 0.16, 0.25);
    }
    ellipse(x, y, 46 * sz, 20 * sz, 40);
    ellipse(x + 28, y + 5, 36 * sz, 17 * sz, 40);
    ellipse(x - 26, y - 2, 30 * sz, 15 * sz, 40);
    ellipse(x + 6, y + 9, 38 * sz, 15 * sz, 40);
}

void drawClouds() {
    for (int i = 0; i < 3; i++)
        drawOneCloud(cldX[i], cldY[i], cldSz[i]);
}

// ==================== BUILDINGS ====================

void drawWindow(float x, float y, float w, float h) {
    if (!isDay) {
        // Random lit/unlit windows at night
        int lit = ((int)(x * 7 + y * 13)) % 3;
        if (lit == 0) {
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glColor4f(1, 0.88, 0.35, 0.25);
            circle(x + w / 2, y + h / 2, w * 1.2, 15);
            glDisable(GL_BLEND);
            glColor3f(1, 0.92, 0.45);
        } else if (lit == 1) {
            glColor3f(0.7, 0.85, 1.0);
        } else {
            glColor3f(0.12, 0.15, 0.22);
        }
    } else {
        glColor3f(0.55, 0.78, 0.92);
    }
    quad(x, y, x + w, y, x + w, y + h, x, y + h);

    // Window frame
    glColor3f(0.3, 0.3, 0.35);
    glLineWidth(1.0);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y); glVertex2f(x + w, y);
    glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();
    // Cross
    glBegin(GL_LINES);
    glVertex2f(x + w / 2, y); glVertex2f(x + w / 2, y + h);
    glVertex2f(x, y + h / 2); glVertex2f(x + w, y + h / 2);
    glEnd();
}

void drawBuilding(float x, float y, float w, float h, float r, float g, float b, int style) {
    // Building body
    if (isDay) glColor3f(r, g, b);
    else glColor3f(r * 0.3, g * 0.3, b * 0.3);
    quad(x, y, x + w, y, x + w, y + h, x, y + h);

    // Building outline
    if (isDay) glColor3f(r * 0.7, g * 0.7, b * 0.7);
    else glColor3f(r * 0.15, g * 0.15, b * 0.15);
    glLineWidth(1.5);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y); glVertex2f(x + w, y);
    glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();

    // Horizontal bands
    if (isDay) glColor3f(r * 0.85, g * 0.85, b * 0.85);
    else glColor3f(r * 0.2, g * 0.2, b * 0.2);
    glLineWidth(1.0);
    for (float j = y + 35; j < y + h; j += 35) {
        glBegin(GL_LINES); glVertex2f(x, j); glVertex2f(x + w, j); glEnd();
    }

    // Windows
    float winW = 10, winH = 15, gap = 8;
    int cols = (int)((w - gap * 2) / (winW + gap));
    float startX = x + (w - cols * (winW + gap) + gap) / 2;

    for (float wy = y + 12; wy + winH < y + h - 5; wy += winH + gap) {
        for (int c = 0; c < cols; c++) {
            drawWindow(startX + c * (winW + gap), wy, winW, winH);
        }
    }

    // Roof details based on style
    if (style == 0) {
        // Flat roof with antenna
        if (isDay) glColor3f(r * 0.6, g * 0.6, b * 0.6);
        else glColor3f(r * 0.15, g * 0.15, b * 0.15);
        quad(x - 3, y + h, x + w + 3, y + h, x + w + 3, y + h + 5, x - 3, y + h + 5);

        // Antenna
        glColor3f(0.4, 0.4, 0.4);
        glLineWidth(2.0);
        glBegin(GL_LINES);
        glVertex2f(x + w / 2, y + h + 5);
        glVertex2f(x + w / 2, y + h + 28);
        glEnd();
        glColor3f(1, 0, 0);
        circle(x + w / 2, y + h + 30, 3, 10);

    } else if (style == 1) {
        // Triangle roof
        if (isDay) glColor3f(r * 0.7, g * 0.5, b * 0.4);
        else glColor3f(r * 0.2, g * 0.15, b * 0.12);
        glBegin(GL_TRIANGLES);
        glVertex2f(x - 5, y + h);
        glVertex2f(x + w / 2, y + h + 30);
        glVertex2f(x + w + 5, y + h);
        glEnd();

    } else {
        // Stepped roof
        if (isDay) glColor3f(r * 0.65, g * 0.65, b * 0.65);
        else glColor3f(r * 0.18, g * 0.18, b * 0.18);
        quad(x + 10, y + h, x + w - 10, y + h, x + w - 10, y + h + 12, x + 10, y + h + 12);
        quad(x + 20, y + h + 12, x + w - 20, y + h + 12, x + w - 20, y + h + 20, x + 20, y + h + 20);
    }

    // Door at ground level
    if (isDay) glColor3f(0.35, 0.25, 0.15);
    else glColor3f(0.15, 0.10, 0.05);
    float dw = 14, dh = 25;
    float dx = x + w / 2 - dw / 2;
    quad(dx, y, dx + dw, y, dx + dw, y + dh, dx, y + dh);

    // Door glow at night
    if (!isDay) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(1, 0.85, 0.4, 0.15);
        circle(dx + dw / 2, y + dh / 2, 18, 15);
        glDisable(GL_BLEND);
    }
}

void drawAllBuildings() {
    // Back row (taller, further)
    drawBuilding(20, 245, 65, 220, 0.60, 0.62, 0.68, 0);
    drawBuilding(95, 245, 55, 260, 0.72, 0.55, 0.50, 1);
    drawBuilding(160, 245, 70, 200, 0.50, 0.60, 0.72, 2);
    drawBuilding(240, 245, 50, 280, 0.65, 0.68, 0.60, 0);
    drawBuilding(300, 245, 75, 230, 0.55, 0.52, 0.65, 1);

    // Gap for mosque area (385 - 550)

    drawBuilding(560, 245, 60, 250, 0.70, 0.58, 0.55, 2);
    drawBuilding(630, 245, 55, 190, 0.58, 0.65, 0.70, 0);
    drawBuilding(695, 245, 70, 300, 0.62, 0.55, 0.62, 1);

    // Gap for park area (775 - 920)

    drawBuilding(930, 245, 65, 240, 0.68, 0.60, 0.55, 0);
    drawBuilding(1005, 245, 80, 320, 0.55, 0.58, 0.68, 2);
    drawBuilding(1095, 245, 55, 210, 0.72, 0.65, 0.58, 1);
    drawBuilding(1160, 245, 70, 270, 0.60, 0.55, 0.70, 0);
    drawBuilding(1240, 245, 65, 230, 0.65, 0.62, 0.55, 2);
}

// ==================== MOSQUE ====================

void drawMosque() {
    float x = 395, y = 245;

    // Base
    if (isDay) glColor3f(0.92, 0.90, 0.84);
    else glColor3f(0.34, 0.32, 0.28);
    quad(x, y, x + 120, y, x + 120, y + 75, x, y + 75);

    // Arched windows
    if (isDay) glColor3f(0.20, 0.55, 0.40);
    else glColor3f(0.08, 0.22, 0.16);
    for (int i = 0; i < 4; i++) {
        float wx = x + 12 + i * 28;
        quad(wx, y + 12, wx + 14, y + 12, wx + 14, y + 42, wx, y + 42);
        glBegin(GL_POLYGON);
        for (int a = 0; a <= 180; a += 8) {
            float rad = a * PI / 180;
            glVertex2f(wx + 7 + 7 * cos(rad), y + 42 + 7 * sin(rad));
        }
        glEnd();
    }

    // Main dome
    if (isDay) glColor3f(0.15, 0.58, 0.38);
    else glColor3f(0.05, 0.22, 0.14);
    glBegin(GL_POLYGON);
    for (int i = 0; i <= 180; i += 3) {
        float a = i * PI / 180;
        glVertex2f(x + 60 + 48 * cos(a), y + 75 + 35 * sin(a));
    }
    glEnd();

    // Dome highlight
    if (isDay) {
        glColor3f(0.20, 0.65, 0.45);
        glBegin(GL_POLYGON);
        for (int i = 30; i <= 150; i += 5) {
            float a = i * PI / 180;
            glVertex2f(x + 56 + 32 * cos(a), y + 78 + 28 * sin(a));
        }
        glEnd();
    }

    // Left minaret
    if (isDay) glColor3f(0.88, 0.86, 0.80);
    else glColor3f(0.32, 0.30, 0.26);
    quad(x - 15, y, x - 3, y, x - 3, y + 100, x - 15, y + 100);

    // Minaret bands
    if (isDay) glColor3f(0.15, 0.55, 0.35);
    else glColor3f(0.05, 0.20, 0.12);
    quad(x - 15, y + 75, x - 3, y + 75, x - 3, y + 80, x - 15, y + 80);
    quad(x - 15, y + 50, x - 3, y + 50, x - 3, y + 53, x - 15, y + 53);

    // Minaret top
    if (isDay) glColor3f(0.15, 0.58, 0.38);
    else glColor3f(0.05, 0.22, 0.14);
    glBegin(GL_TRIANGLES);
    glVertex2f(x - 18, y + 100); glVertex2f(x - 9, y + 125); glVertex2f(x, y + 100);
    glEnd();

    // Crescent
    glColor3f(1, 0.85, 0);
    circle(x - 9, y + 128, 4, 15);
    if (isDay) glColor3f(0.15, 0.58, 0.38);
    else glColor3f(0.05, 0.22, 0.14);
    circle(x - 7.5, y + 129, 3, 15);

    // Right minaret
    if (isDay) glColor3f(0.88, 0.86, 0.80);
    else glColor3f(0.32, 0.30, 0.26);
    quad(x + 123, y, x + 135, y, x + 135, y + 100, x + 123, y + 100);

    if (isDay) glColor3f(0.15, 0.55, 0.35);
    else glColor3f(0.05, 0.20, 0.12);
    quad(x + 123, y + 75, x + 135, y + 75, x + 135, y + 80, x + 123, y + 80);
    quad(x + 123, y + 50, x + 135, y + 50, x + 135, y + 53, x + 123, y + 53);

    if (isDay) glColor3f(0.15, 0.58, 0.38);
    else glColor3f(0.05, 0.22, 0.14);
    glBegin(GL_TRIANGLES);
    glVertex2f(x + 120, y + 100); glVertex2f(x + 129, y + 125); glVertex2f(x + 138, y + 100);
    glEnd();

    glColor3f(1, 0.85, 0);
    circle(x + 129, y + 128, 4, 15);
    if (isDay) glColor3f(0.15, 0.58, 0.38);
    else glColor3f(0.05, 0.22, 0.14);
    circle(x + 130.5, y + 129, 3, 15);
}

// ==================== CLOCK TOWER ====================

void drawClockTower() {
    float x = 770, y = 245;

    // Tower body
    if (isDay) glColor3f(0.75, 0.55, 0.40);
    else glColor3f(0.30, 0.22, 0.16);
    quad(x, y, x + 35, y, x + 35, y + 130, x, y + 130);

    // Bands
    if (isDay) glColor3f(0.68, 0.48, 0.35);
    else glColor3f(0.26, 0.18, 0.12);
    quad(x, y + 100, x + 35, y + 100, x + 35, y + 105, x, y + 105);
    quad(x, y + 60, x + 35, y + 60, x + 35, y + 63, x, y + 63);

    // Roof
    if (isDay) glColor3f(0.60, 0.35, 0.25);
    else glColor3f(0.25, 0.14, 0.10);
    glBegin(GL_TRIANGLES);
    glVertex2f(x - 5, y + 130); glVertex2f(x + 17.5, y + 158); glVertex2f(x + 40, y + 130);
    glEnd();

    // Clock face
    glColor3f(0.95, 0.95, 0.90);
    circle(x + 17.5, y + 115, 12, 30);
    glColor3f(0.3, 0.3, 0.3);
    glLineWidth(1.0);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 30; i++) {
        float a = 2 * PI * i / 30;
        glVertex2f(x + 17.5 + 12 * cos(a), y + 115 + 12 * sin(a));
    }
    glEnd();

    // Clock hands
    glColor3f(0.1, 0.1, 0.1);
    glLineWidth(2.0);
    // Hour hand
    float hAngle = (sunAngle * 0.01) * PI / 180;
    glBegin(GL_LINES);
    glVertex2f(x + 17.5, y + 115);
    glVertex2f(x + 17.5 + 7 * sin(hAngle), y + 115 + 7 * cos(hAngle));
    glEnd();
    // Minute hand
    glLineWidth(1.5);
    float mAngle = (sunAngle * 0.1) * PI / 180;
    glBegin(GL_LINES);
    glVertex2f(x + 17.5, y + 115);
    glVertex2f(x + 17.5 + 10 * sin(mAngle), y + 115 + 10 * cos(mAngle));
    glEnd();

    // Clock numbers (12 marks)
    glColor3f(0.2, 0.2, 0.2);
    for (int i = 0; i < 12; i++) {
        float a = i * 30 * PI / 180;
        float mx = x + 17.5 + 10 * sin(a);
        float my = y + 115 + 10 * cos(a);
        circle(mx, my, 1, 6);
    }

    // Flag on top
    glColor3f(0.4, 0.4, 0.4);
    glLineWidth(2);
    glBegin(GL_LINES);
    glVertex2f(x + 17.5, y + 158); glVertex2f(x + 17.5, y + 175);
    glEnd();

    // Bangladesh flag
    glColor3f(0.0, 0.40, 0.20);
    quad(x + 18, y + 165, x + 35, y + 165, x + 35, y + 175, x + 18, y + 175);
    glColor3f(0.95, 0.15, 0.20);
    circle(x + 26.5, y + 170, 4, 15);
}

// ==================== PARK ====================

void drawParkTree(float x, float y, float s) {
    if (isDay) glColor3f(0.42, 0.28, 0.10);
    else glColor3f(0.18, 0.12, 0.04);
    quad(x - 4 * s, y, x + 4 * s, y, x + 3.5 * s, y + 40 * s, x - 3.5 * s, y + 40 * s);

    if (isDay) glColor3f(0.15, 0.52, 0.15);
    else glColor3f(0.05, 0.18, 0.05);
    circle(x, y + 55 * s, 25 * s, 35);
    if (isDay) glColor3f(0.20, 0.58, 0.20);
    else glColor3f(0.07, 0.22, 0.07);
    circle(x - 14 * s, y + 45 * s, 18 * s, 35);
    circle(x + 14 * s, y + 45 * s, 18 * s, 35);
    if (isDay) {
        glColor3f(0.25, 0.62, 0.25);
        circle(x + 3, y + 60 * s, 12 * s, 20);
    }
}

void drawBench(float x, float y) {
    // Seat
    if (isDay) glColor3f(0.55, 0.38, 0.18);
    else glColor3f(0.25, 0.17, 0.08);
    quad(x, y + 12, x + 40, y + 12, x + 40, y + 16, x, y + 16);

    // Backrest
    quad(x + 2, y + 16, x + 38, y + 16, x + 38, y + 28, x + 2, y + 28);

    // Legs
    if (isDay) glColor3f(0.40, 0.30, 0.12);
    else glColor3f(0.18, 0.12, 0.05);
    quad(x + 3, y, x + 6, y, x + 6, y + 12, x + 3, y + 12);
    quad(x + 34, y, x + 37, y, x + 37, y + 12, x + 34, y + 12);
}

void drawPark() {
    // Park ground
    if (isDay) glColor3f(0.40, 0.68, 0.22);
    else glColor3f(0.12, 0.24, 0.07);
    quad(815, 245, 920, 245, 920, 248, 815, 248);

    // Fence
    if (isDay) glColor3f(0.6, 0.6, 0.6);
    else glColor3f(0.25, 0.25, 0.25);
    glLineWidth(1.5);
    glBegin(GL_LINES);
    glVertex2f(815, 260); glVertex2f(920, 260);
    glVertex2f(815, 252); glVertex2f(920, 252);
    glEnd();
    for (int i = 815; i <= 920; i += 12) {
        glBegin(GL_LINES);
        glVertex2f(i, 245); glVertex2f(i, 265);
        glEnd();
    }

    drawParkTree(840, 248, 0.65);
    drawParkTree(900, 248, 0.55);
    drawBench(852, 245);

    // Flowers in park
    if (isDay) {
        float fcolors[][3] = {{1, 0.3, 0.4}, {1, 0.7, 0.2}, {0.8, 0.3, 0.7}, {1, 0.2, 0.5}};
        for (int i = 0; i < 6; i++) {
            float fx = 820 + i * 17;
            int ci = i % 4;
            glColor3f(0.2, 0.5, 0.1);
            glLineWidth(1.5);
            glBegin(GL_LINES);
            glVertex2f(fx, 245); glVertex2f(fx, 252);
            glEnd();
            glColor3f(fcolors[ci][0], fcolors[ci][1], fcolors[ci][2]);
            circle(fx, 254, 3, 10);
            glColor3f(1, 1, 0.3);
            circle(fx, 254, 1.5, 8);
        }
    }
}

// ==================== ROAD ====================

void drawRoad() {
    // Footpath top
    if (isDay) glColor3f(0.72, 0.68, 0.62);
    else glColor3f(0.28, 0.25, 0.22);
    quad(0, 230, W, 230, W, 248, 0, 248);

    // Road surface
    if (isDay) glColor3f(0.30, 0.30, 0.32);
    else glColor3f(0.12, 0.12, 0.14);
    quad(0, 120, W, 120, W, 230, 0, 230);

    // Road edge lines
    glColor3f(1, 1, 0.8);
    glLineWidth(2.5);
    glBegin(GL_LINES);
    glVertex2f(0, 228); glVertex2f(W, 228);
    glVertex2f(0, 122); glVertex2f(W, 122);
    glEnd();

    // Lane divider (dashed)
    glColor3f(1, 1, 0.85);
    glLineWidth(2.0);
    for (int i = 0; i < W; i += 40) {
        glBegin(GL_LINES);
        glVertex2f(i, 175); glVertex2f(i + 22, 175);
        glEnd();
    }

    // Footpath bottom
    if (isDay) glColor3f(0.72, 0.68, 0.62);
    else glColor3f(0.28, 0.25, 0.22);
    quad(0, 100, W, 100, W, 122, 0, 122);

    // Footpath tiles
    if (isDay) glColor3f(0.68, 0.64, 0.58);
    else glColor3f(0.24, 0.22, 0.18);
    glLineWidth(0.8);
    for (int i = 0; i < W; i += 25) {
        glBegin(GL_LINES);
        glVertex2f(i, 100); glVertex2f(i, 122);
        glVertex2f(i, 230); glVertex2f(i, 248);
        glEnd();
    }

    // Zebra crossing
    glColor3f(1, 1, 1);
    for (int i = 0; i < 8; i++) {
        float zx = 640 + i * 12;
        quad(zx, 122, zx + 8, 122, zx + 8, 228, zx, 228);
    }
}

// ==================== LAKE/RIVER ====================

void drawLake() {
    // Water body at bottom
    if (isDay) glColor3f(0.15, 0.50, 0.72);
    else glColor3f(0.05, 0.18, 0.32);

    glBegin(GL_QUADS);
    if (isDay) {
        glColor3f(0.12, 0.42, 0.65);
        glVertex2f(0, 0); glVertex2f(W, 0);
        glColor3f(0.18, 0.55, 0.78);
        glVertex2f(W, 100); glVertex2f(0, 100);
    } else {
        glColor3f(0.03, 0.12, 0.25);
        glVertex2f(0, 0); glVertex2f(W, 0);
        glColor3f(0.06, 0.18, 0.32);
        glVertex2f(W, 100); glVertex2f(0, 100);
    }
    glEnd();

    // Waves
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    for (int row = 10; row < 95; row += 12) {
        if (isDay) glColor4f(0.4, 0.75, 0.95, 0.3);
        else glColor4f(0.1, 0.25, 0.45, 0.2);
        glLineWidth(1.0);
        glBegin(GL_LINE_STRIP);
        for (int x = 0; x < W; x += 4) {
            float w = 2.5 * sin((x + waveOff + row * 3) * 0.04) +
                      1.2 * sin((x + waveOff * 1.4) * 0.07);
            glVertex2f(x, row + w);
        }
        glEnd();
    }

    // Sparkles
    if (isDay) {
        for (int i = 0; i < 20; i++) {
            float sx = (i * 89 + (int)(waveOff * 0.4)) % W;
            float sy = 10 + (i * 31) % 80;
            float sp = 0.3 + 0.7 * fabs(sin(waveOff * 0.04 + i * 1.3));
            glColor4f(1, 1, 1, sp * 0.4);
            circle(sx, sy, 1.5, 8);
        }
    }

    // Moon reflection at night
    if (!isDay) {
        for (int i = 0; i < 6; i++) {
            float rx = W / 2 + 20 * sin(waveOff * 0.015 + i);
            float ry = 50 + i * 10;
            float a = 0.12 - i * 0.018;
            glColor4f(0.8, 0.8, 0.9, a);
            ellipse(rx, ry, 10 - i, 2, 12);
        }
    }
    glDisable(GL_BLEND);

    // Railing/wall above water
    if (isDay) glColor3f(0.55, 0.52, 0.48);
    else glColor3f(0.22, 0.20, 0.18);
    quad(0, 96, W, 96, W, 103, 0, 103);

    // Railing posts
    for (int i = 0; i < W; i += 30) {
        quad(i, 96, i + 4, 96, i + 4, 112, i, 112);
    }
    // Top rail
    quad(0, 110, W, 110, W, 113, 0, 113);
}

// ==================== VEHICLES ====================

void drawCar(float x, float y, float r, float g, float b, int dir) {
    // Car body
    if (isDay) glColor3f(r, g, b);
    else glColor3f(r * 0.4, g * 0.4, b * 0.4);
    quad(x, y, x + 55, y, x + 55, y + 18, x, y + 18);

    // Car top
    if (isDay) glColor3f(r * 0.85, g * 0.85, b * 0.85);
    else glColor3f(r * 0.3, g * 0.3, b * 0.3);
    quad(x + 10, y + 18, x + 45, y + 18, x + 40, y + 32, x + 15, y + 32);

    // Windshields
    if (isDay) glColor3f(0.6, 0.82, 0.95);
    else glColor3f(0.3, 0.45, 0.55);
    quad(x + 12, y + 19, x + 26, y + 19, x + 24, y + 30, x + 16, y + 30);
    quad(x + 28, y + 19, x + 43, y + 19, x + 39, y + 30, x + 30, y + 30);

    // Wheels
    glColor3f(0.15, 0.15, 0.15);
    circle(x + 13, y - 2, 6, 18);
    circle(x + 42, y - 2, 6, 18);
    glColor3f(0.5, 0.5, 0.5);
    circle(x + 13, y - 2, 3, 12);
    circle(x + 42, y - 2, 3, 12);

    // Headlights
    if (dir == 1) {
        if (!isDay) glColor3f(1, 1, 0.7);
        else glColor3f(1, 0.95, 0.7);
        circle(x + 53, y + 8, 3, 10);
        // Taillight
        glColor3f(0.9, 0.1, 0.1);
        circle(x + 2, y + 8, 2.5, 10);
    } else {
        if (!isDay) glColor3f(1, 1, 0.7);
        else glColor3f(1, 0.95, 0.7);
        circle(x + 2, y + 8, 3, 10);
        glColor3f(0.9, 0.1, 0.1);
        circle(x + 53, y + 8, 2.5, 10);
    }

    // Night headlight beam
    if (!isDay) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        if (dir == 1) {
            glBegin(GL_TRIANGLES);
            glColor4f(1, 1, 0.7, 0.15);
            glVertex2f(x + 55, y + 5);
            glVertex2f(x + 55, y + 12);
            glColor4f(1, 1, 0.7, 0.0);
            glVertex2f(x + 105, y + 8);
            glEnd();
        } else {
            glBegin(GL_TRIANGLES);
            glColor4f(1, 1, 0.7, 0.15);
            glVertex2f(x, y + 5);
            glVertex2f(x, y + 12);
            glColor4f(1, 1, 0.7, 0.0);
            glVertex2f(x - 50, y + 8);
            glEnd();
        }
        glDisable(GL_BLEND);
    }
}

void drawBus(float x, float y) {
    // Bus body
    if (isDay) glColor3f(0.20, 0.55, 0.30);
    else glColor3f(0.08, 0.22, 0.12);
    quad(x, y, x + 100, y, x + 100, y + 35, x, y + 35);

    // Bus stripe
    if (isDay) glColor3f(0.95, 0.85, 0.20);
    else glColor3f(0.45, 0.40, 0.10);
    quad(x, y + 15, x + 100, y + 15, x + 100, y + 20, x, y + 20);

    // Windows
    if (isDay) glColor3f(0.55, 0.80, 0.95);
    else glColor3f(0.8, 0.75, 0.5);
    for (int i = 0; i < 6; i++) {
        float wx = x + 8 + i * 15;
        quad(wx, y + 22, wx + 10, y + 22, wx + 10, y + 32, wx, y + 32);
    }

    // Wheels
    glColor3f(0.15, 0.15, 0.15);
    circle(x + 18, y - 3, 7, 18);
    circle(x + 82, y - 3, 7, 18);
    glColor3f(0.5, 0.5, 0.5);
    circle(x + 18, y - 3, 3.5, 12);
    circle(x + 82, y - 3, 3.5, 12);

    // Headlights
    glColor3f(1, 1, 0.7);
    circle(x + 98, y + 6, 3, 10);
    circle(x + 98, y + 12, 3, 10);
}

// ==================== TRAFFIC LIGHT ====================

void drawTrafficLight() {
    float x = 615, y = 248;

    // Pole
    glColor3f(0.35, 0.35, 0.35);
    quad(x, y, x + 5, y, x + 5, y + 70, x, y + 70);

    // Box
    glColor3f(0.2, 0.2, 0.2);
    quad(x - 8, y + 45, x + 13, y + 45, x + 13, y + 80, x - 8, y + 80);

    // Lights
    float cx = x + 2.5;
    // Red
    if (trafficState == 2) glColor3f(1, 0.1, 0.1);
    else glColor3f(0.3, 0.1, 0.1);
    circle(cx, y + 72, 4.5, 15);

    // Yellow
    if (trafficState == 1) glColor3f(1, 0.9, 0.1);
    else glColor3f(0.3, 0.25, 0.05);
    circle(cx, y + 61, 4.5, 15);

    // Green
    if (trafficState == 0) glColor3f(0.1, 1, 0.2);
    else glColor3f(0.05, 0.25, 0.08);
    circle(cx, y + 50, 4.5, 15);

    // Glow effect for active light
    if (!isDay) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        if (trafficState == 2) { glColor4f(1, 0.1, 0.1, 0.15); circle(cx, y + 72, 15, 20); }
        if (trafficState == 1) { glColor4f(1, 0.9, 0.1, 0.15); circle(cx, y + 61, 15, 20); }
        if (trafficState == 0) { glColor4f(0.1, 1, 0.2, 0.15); circle(cx, y + 50, 15, 20); }
        glDisable(GL_BLEND);
    }
}

// ==================== STREET LIGHTS ====================

void drawStreetLight(float x) {
    // Pole
    glColor3f(0.35, 0.35, 0.38);
    quad(x, 248, x + 4, 248, x + 4, 330, x, 330);

    // Arm
    quad(x + 4, 325, x + 22, 325, x + 22, 328, x + 4, 328);

    // Lamp housing
    if (isDay) glColor3f(0.4, 0.4, 0.42);
    else glColor3f(0.3, 0.3, 0.32);
    quad(x + 14, 318, x + 28, 318, x + 28, 325, x + 14, 325);

    // Light
    if (!isDay) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        // Glow
        glColor4f(1, 0.92, 0.5, 0.08);
        circle(x + 21, 310, 45, 30);
        glColor4f(1, 0.92, 0.5, 0.12);
        circle(x + 21, 315, 25, 25);

        // Light cone on ground
        glBegin(GL_TRIANGLES);
        glColor4f(1, 0.92, 0.5, 0.12);
        glVertex2f(x + 15, 318);
        glVertex2f(x + 27, 318);
        glColor4f(1, 0.92, 0.5, 0.0);
        glVertex2f(x + 21, 248);
        glEnd();
        glDisable(GL_BLEND);
    }

    glColor3f(1, 0.95, 0.6);
    if (!isDay) glColor3f(1, 0.95, 0.7);
    else glColor3f(0.85, 0.85, 0.80);
    circle(x + 21, 320, 4, 12);
}

// ==================== BIRDS ====================

void drawBirds() {
    if (isDay) glColor3f(0.12, 0.12, 0.12);
    else glColor3f(0.5, 0.5, 0.5);
    glLineWidth(2.0);
    for (int i = 0; i < 5; i++) {
        float bx = brdX + i * 22;
        float by = brdY + abs(i - 2) * 8;
        float flap = 6 * sin(glutGet(GLUT_ELAPSED_TIME) * 0.008 + i * 0.7);
        glBegin(GL_LINE_STRIP);
        glVertex2f(bx - 9, by + flap);
        glVertex2f(bx - 3, by + flap * 0.5 + 2);
        glVertex2f(bx, by);
        glVertex2f(bx + 3, by + flap * 0.5 + 2);
        glVertex2f(bx + 9, by + flap);
        glEnd();
    }
}

// ==================== AIRPLANE ====================

void drawAirplane() {
    float x = planeX, y = 670;

    // Fuselage
    if (isDay) glColor3f(0.90, 0.90, 0.92);
    else glColor3f(0.40, 0.40, 0.42);
    ellipse(x, y, 35, 6, 25);

    // Nose
    if (isDay) glColor3f(0.25, 0.35, 0.55);
    else glColor3f(0.12, 0.15, 0.25);
    glBegin(GL_TRIANGLES);
    glVertex2f(x + 35, y); glVertex2f(x + 48, y); glVertex2f(x + 35, y + 3);
    glEnd();

    // Wings
    if (isDay) glColor3f(0.82, 0.82, 0.85);
    else glColor3f(0.35, 0.35, 0.38);
    glBegin(GL_POLYGON);
    glVertex2f(x - 5, y + 5);
    glVertex2f(x + 12, y + 5);
    glVertex2f(x + 8, y + 22);
    glVertex2f(x - 8, y + 22);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(x - 5, y - 5);
    glVertex2f(x + 12, y - 5);
    glVertex2f(x + 8, y - 18);
    glVertex2f(x - 8, y - 18);
    glEnd();

    // Tail
    if (isDay) glColor3f(0.15, 0.45, 0.70);
    else glColor3f(0.06, 0.18, 0.30);
    glBegin(GL_TRIANGLES);
    glVertex2f(x - 30, y + 5);
    glVertex2f(x - 20, y + 5);
    glVertex2f(x - 28, y + 20);
    glEnd();

    // Engine trail
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    for (int i = 0; i < 5; i++) {
        float alpha = 0.15 - i * 0.025;
        glColor4f(0.8, 0.8, 0.8, alpha);
        circle(x - 38 - i * 18, y, 3 - i * 0.3, 10);
    }
    glDisable(GL_BLEND);

    // Blinking light
    float blink = sin(glutGet(GLUT_ELAPSED_TIME) * 0.005);
    if (blink > 0) {
        glColor3f(1, 0.2, 0.2);
        circle(x - 28, y + 18, 2, 8);
        circle(x + 10, y + 20, 1.5, 8);
    }
}

// ==================== PEDESTRIANS ====================

void drawPedestrian(float x, float y, int dir) {
    float legOff = (pedFrame % 2 == 0) ? 5 : -5;

    // Shadow
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0, 0, 0, 0.12);
    ellipse(x, y - 12, 10, 2.5, 12);
    glDisable(GL_BLEND);

    // Legs
    if (isDay) glColor3f(0.28, 0.20, 0.10);
    else glColor3f(0.12, 0.08, 0.04);
    glLineWidth(2.5);
    glBegin(GL_LINES);
    glVertex2f(x - 2, y); glVertex2f(x - 2 + legOff, y - 12);
    glVertex2f(x + 2, y); glVertex2f(x + 2 - legOff, y - 12);
    glEnd();

    // Body
    if (isDay) glColor3f(0.25, 0.42, 0.68);
    else glColor3f(0.10, 0.18, 0.30);
    quad(x - 5, y, x + 5, y, x + 5, y + 18, x - 5, y + 18);

    // Arms
    if (isDay) glColor3f(0.65, 0.50, 0.32);
    else glColor3f(0.30, 0.22, 0.14);
    glLineWidth(2.0);
    glBegin(GL_LINES);
    glVertex2f(x - 5, y + 15); glVertex2f(x - 11 + legOff, y + 5);
    glVertex2f(x + 5, y + 15); glVertex2f(x + 11 - legOff, y + 5);
    glEnd();

    // Head
    if (isDay) glColor3f(0.70, 0.52, 0.35);
    else glColor3f(0.32, 0.24, 0.16);
    circle(x, y + 23, 5, 18);
}

// ==================== FIREFLIES ====================

void drawFireflies() {
    if (isDay) return;
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    for (int i = 0; i < 15; i++) {
        glColor4f(0.95, 0.95, 0.4, ffB[i] * 0.3);
        circle(ffX[i], ffY[i], 5, 12);
        glColor4f(1, 1, 0.5, ffB[i] * 0.8);
        circle(ffX[i], ffY[i], 2, 10);
    }
    glDisable(GL_BLEND);
}

// ==================== RAIN ====================

void drawRain() {
    if (!isRaining) return;
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glColor4f(0.3, 0.3, 0.35, 0.12);
    quad(0, 0, W, 0, W, H, 0, H);

    glColor4f(0.55, 0.68, 0.85, 0.55);
    glLineWidth(1.2);
    for (int i = 0; i < 200; i++) {
        glBegin(GL_LINES);
        glVertex2f(rain[i][0], rain[i][1]);
        glVertex2f(rain[i][0] - 2, rain[i][1] - 14);
        glEnd();
        if (rain[i][1] < 125 && rain[i][1] > 118) {
            glColor4f(0.55, 0.68, 0.85, 0.25);
            circle(rain[i][0], 122, 2, 6);
            glColor4f(0.55, 0.68, 0.85, 0.55);
        }
    }
    glDisable(GL_BLEND);
}

// ==================== HUD ====================

void drawHUD() {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0, 0, 0, 0.40);
    quad(0, H - 32, 380, H - 32, 380, H, 0, H);
    glDisable(GL_BLEND);

    glColor3f(1, 1, 1);
    text(12, H - 22, "City Scenery - OpenGL Project", GLUT_BITMAP_HELVETICA_18);

    glEnable(GL_BLEND);
    glColor4f(0, 0, 0, 0.40);
    quad(0, 0, W, 0, W, 25, 0, 25);
    glDisable(GL_BLEND);

    glColor3f(0.85, 0.90, 0.70);
    text(15, 8, "Controls:  [D] Day   [N] Night   [R] Rain   [S] Stop/Start   [Q] Quit",
         GLUT_BITMAP_HELVETICA_12);

    if (isDay) {
        glColor3f(1, 0.92, 0.15);
        text(W - 125, H - 22, "Mode: DAY", GLUT_BITMAP_HELVETICA_12);
    } else {
        glColor3f(0.55, 0.55, 1);
        text(W - 135, H - 22, "Mode: NIGHT", GLUT_BITMAP_HELVETICA_12);
    }
    if (isRaining) {
        glColor3f(0.45, 0.65, 1);
        text(W - 135, H - 40, "Rain: ON", GLUT_BITMAP_HELVETICA_12);
    }
}

// ==================== DISPLAY ====================

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    drawSky();
    drawStars();
    drawSun();
    drawMoon();
    drawClouds();
    drawAllBuildings();
    drawMosque();
    drawClockTower();
    drawPark();
    drawRoad();

    // Street lights
    drawStreetLight(80);
    drawStreetLight(250);
    drawStreetLight(450);
    drawStreetLight(700);
    drawStreetLight(870);
    drawStreetLight(1050);
    drawStreetLight(1250);

    drawTrafficLight();

    drawLake();

    // Vehicles - upper lane (left to right)
    drawCar(car1X, 192, 0.85, 0.20, 0.20, 1);
    drawBus(busX, 185);

    // Vehicles - lower lane (right to left)
    drawCar(car2X, 138, 0.20, 0.40, 0.85, -1);
    drawCar(car3X, 140, 0.90, 0.70, 0.15, -1);

    // Pedestrians on footpath
    drawPedestrian(ped1X, 240, 1);
    drawPedestrian(ped2X, 240, -1);

    drawBirds();
    drawAirplane();
    drawFireflies();
    drawRain();
    drawHUD();

    glutSwapBuffers();
}

// ==================== TIMER ====================

void timer(int v) {
    if (isAnimating) {
        sunAngle += 0.8;
        if (sunAngle >= 360) sunAngle = 0;

        waveOff += 1.2;

        // Clouds
        for (int i = 0; i < 3; i++) {
            cldX[i] += cldSpd[i];
            if (cldX[i] > W + 100) cldX[i] = -120;
        }

        // Birds
        brdX += 1.0;
        brdY += 0.3 * sin(brdX * 0.025);
        if (brdX > W + 150) { brdX = -150; brdY = 570 + rand() % 80; }

        // Airplane
        planeX += 1.8;
        if (planeX > W + 300) planeX = -250;

        // Cars
        car1X += 1.2;
        if (car1X > W + 100) car1X = -130;

        car2X -= 1.5;
        if (car2X < -120) car2X = W + 100;

        busX += 0.8;
        if (busX > W + 150) busX = -260;

        car3X -= 1.0;
        if (car3X < -120) car3X = W + 150;

        // Pedestrians
        ped1X += 0.4 * ped1Dir;
        if (ped1X > W + 30) ped1Dir = -1;
        if (ped1X < -30) ped1Dir = 1;

        ped2X += 0.35 * ped2Dir;
        if (ped2X > W + 30) ped2Dir = -1;
        if (ped2X < -30) ped2Dir = 1;

        pedFrame = (int)(ped1X / 10) % 2;

        // Traffic light
        trafficTimer++;
        if (trafficTimer > 180) {
            trafficTimer = 0;
            trafficState = (trafficState + 1) % 3;
        }

        // Stars
        for (int i = 0; i < 60; i++)
            starB[i] = 0.3 + 0.7 * fabs(sin(glutGet(GLUT_ELAPSED_TIME) * 0.0015 + i * 0.8));

        // Fireflies
        ffPhase += 0.02;
        for (int i = 0; i < 15; i++) {
            ffX[i] += 0.5 * sin(ffPhase + i * 1.2);
            ffY[i] += 0.3 * cos(ffPhase + i * 0.8);
            ffB[i] = 0.2 + 0.8 * fabs(sin(ffPhase * 2 + i * 1.5));
            if (ffX[i] < 30) ffX[i] = 30;
            if (ffX[i] > W - 30) ffX[i] = W - 30;
            if (ffY[i] < 200) ffY[i] = 200;
            if (ffY[i] > 380) ffY[i] = 380;
        }

        // Rain
        if (isRaining) {
            for (int i = 0; i < 200; i++) {
                rain[i][1] -= 9;
                rain[i][0] -= 1.5;
                if (rain[i][1] < 50) {
                    rain[i][1] = H + rand() % 150;
                    rain[i][0] = rand() % (W + 100);
                }
            }
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

// ==================== KEYBOARD ====================

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 'd': case 'D': isDay = 1; break;
        case 'n': case 'N': isDay = 0; break;
        case 'r': case 'R': isRaining = !isRaining; if (isRaining) initRain(); break;
        case 's': case 'S': isAnimating = !isAnimating; break;
        case 'q': case 'Q': exit(0); break;
    }
    glutPostRedisplay();
}

// ==================== RESHAPE ====================

void reshape(int w, int h) {
    W = w; H = h;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, w, 0, h);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// ==================== MAIN ====================

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(W, H);
    glutInitWindowPosition(60, 20);
    glutCreateWindow("City Scenery - Computer Graphics Project");

    glClearColor(0, 0, 0, 1);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    initStars();
    initRain();
    initFF();

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, W, 0, H);
    glMatrixMode(GL_MODELVIEW);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(0, timer, 0);

    glutMainLoop();
    return 0;
}
