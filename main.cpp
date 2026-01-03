#include <cstdio>
#include <GL/gl.h>
#include <GL/glut.h>
#include <cmath>
#include <iostream>
#include <string.h>
#include <stdlib.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

using namespace std;

bool isNight_S = false;
bool Rain_Sday_S = false;
float cloudSS = 0;
float cloudSS2 = 0;
float bus1X = -350;
float bus2X = -1400;
float busSpeed = 2;
float wheelAngle = 0;
bool isMoving = true;
float Plane_SX = 1200.0f;

// Struct for clouds
struct cloudS
{
    void drawDaycloudS();
    void DaycloudS();
    void movecloudS();
};

cloudS cloudSObj_S;

// Forward declarations of scene functions
void DrawCircle1(float cx, float cy, float r, int num_segments);
void timer_S(int value);
void DaySky_S();
void Sun_S();
void DayBuilding1_S();
void DayBuilding2_S();
void DayBuilding3_S();
void DayBuilding4_S();
void StationaryShop();
void Shade();
void School();
void College();
void Tree_S();
void BG();
void Road_S();
void update_S(int value);
void drawWheel_S(int cx, int cy);
void Bus1();
void Bus2();
void Plane_S();
void updatePlane_S(int value);
void Rain_S(int value);
void drawText_S(const char* text, float x, float y);
void drawText_S1(const char* text, float x, float y);
void drawSecnery1();


// Function to draw a filled circle
void DrawCircle1(float cx, float cy, float r, int num_segments)//SUN1
{
    glBegin(GL_TRIANGLE_FAN);
    for (int i = 0; i < num_segments; i++)
    {
        float theta = 2.0f * 3.1415926f * float(i) / float(num_segments);
        float x = r * cosf(theta);
        float y = r * sinf(theta);
        glVertex2f(x + cx, y + cy);
    }
    glEnd();
}

void cloudS::drawDaycloudS()
{
    if (isNight_S) {
        glColor3ub(105, 105, 105);
    } else {
        glColor3ub(255, 255, 255);
    }
    DrawCircle1(246, 486, 23, 100); // cloudS part 1
    DrawCircle1(290, 509, 40, 100); // cloudS part 2
    DrawCircle1(350, 494, 36, 100); // cloudS part 3

    // Connecting rectangle
    glBegin(GL_QUADS);
    glVertex2i(246, 480);
    glVertex2i(246, 463);
    glVertex2i(350, 459);
    glVertex2i(350, 480);
    glEnd();
}

void cloudS::DaycloudS()
{
    glPushMatrix();
    glTranslatef(cloudSS, cloudSS2, 0); // Apply translation for movement

    // cloudS 1
    glPushMatrix();
    glTranslated(350, -25, 0);
    drawDaycloudS();
    glPopMatrix();

    // cloudS 2
    glPushMatrix();
    glTranslated(-150, 0, 0);
    drawDaycloudS();
    glPopMatrix();

    // cloudS 3
    glPushMatrix();
    glTranslated(200, 50, 0);
    drawDaycloudS();
    glPopMatrix();

    // cloudS 4
    glPushMatrix();
    glTranslated(600, -0, 0);
    drawDaycloudS();
    glPopMatrix();

    glPopMatrix();
}

void cloudS::movecloudS()
{
    cloudSS += 0.8;
    if (cloudSS > 1200)
    {
        cloudSS = -1200;
    }
}

void timer_S(int value)
{
    cloudSObj_S.movecloudS();
    glutPostRedisplay();
    glutTimerFunc(16, timer_S, 0);
}

void DaySky_S()
{
    if (isNight_S) {
        glColor3ub(25, 25, 112); // Night sky
    } else {
        glColor3ub(135, 206, 235); // Day sky
    }
    glBegin(GL_QUADS);
    glVertex2i(0, 600);
    glVertex2i(0, 300);
    glVertex2i(1200, 300);
    glVertex2i(1200, 600);
    glEnd();
}

void Sun_S() //SunMoon
{
    if (isNight_S) {
        glColor3ub(200, 200, 200); // Moon color
    } else {
        glColor3ub(255, 255, 0); // Sun_S color
    }

    if(!Rain_Sday_S)
    {
        glBegin(GL_TRIANGLE_FAN);
        int Sun_SCenterX = 1000;
        int Sun_SCenterY = 500;
        float Sun_SRadius = 60.0;

        for (int angle = 0; angle <= 360; angle += 10) {
            float theta = angle * (M_PI / 180.0);
            glVertex2d(Sun_SCenterX + Sun_SRadius * cos(theta),
                       Sun_SCenterY + Sun_SRadius * sin(theta));
        }
    glEnd();
    }
}

void DayBuilding1_S() //DayBuilding1
{
    if (isNight_S) {
        glColor3ub(50, 50, 50); // Darker building
    } else {
        glColor3ub(255, 230, 0);
    }
    // Side pillar
    glBegin(GL_QUADS);
    glVertex2i(10, 220);
    glVertex2i(30, 220);
    glVertex2i(30, 460);
    glVertex2i(10, 440);
    glEnd();

    if (isNight_S) {
        glColor3ub(50, 50, 50); // Darker building
    } else {
        glColor3ub(255, 255, 0);
    }
    // Body
    glBegin(GL_QUADS);
    glVertex2i(30, 220);
    glVertex2i(90, 220);
    glVertex2i(90, 460);
    glVertex2i(30, 460);
    glEnd();

    int xStart = 38, yStart = 420;
    int windowWidth = 10, windowHeight = 10;
    int windowSpacing = 15;

    // Loop through all window positions (21 windows)
    for (int i = 0; i < 21; ++i)
    {
        int xPos = xStart + (i % 3) * windowSpacing;
        int yPos = yStart - (i / 3) * windowSpacing;

        if (isNight_S) {
            glColor3ub(255, 140, 0); // Orange window light for night
        } else {
            glColor3ub(100, 70, 255);
        }
        glBegin(GL_QUADS);
        glVertex2i(xPos, yPos);
        glVertex2i(xPos + windowWidth, yPos);
        glVertex2i(xPos + windowWidth, yPos + windowHeight);
        glVertex2i(xPos, yPos + windowHeight);
        glEnd();
    }
}

void DayBuilding2_S() { //DayBuilding2

    if (isNight_S) {
        glColor3ub(80, 50, 50);
    } else {
        glColor3ub(200, 99, 71);
    }
    glBegin(GL_QUADS);
    glVertex2i(100, 220);
    glVertex2i(116, 220);
    glVertex2i(116, 460);
    glVertex2i(100, 460);
    glEnd();

    //Body
    if (isNight_S) {
        glColor3ub(30, 30, 60); // Darker building
    } else {
        glColor3ub(255, 99, 71);
    }
    glBegin(GL_QUADS);
    glVertex2i(116, 220);
    glVertex2i(189, 220);
    glVertex2i(189, 460);
    glVertex2i(116, 460);
    glEnd();

    //Window
    if (isNight_S) {
        glColor3ub(255, 233, 100); // Darker building
    } else {
        glColor3ub(100, 70, 255);
    }
    // Draw windows 1-3 (vertical windows)
    for (int i = 0; i < 3; ++i) {
        int x1 = 126 + (i * 20); // Offset X position for each window
        glBegin(GL_QUADS);
        glVertex2i(x1, 440); // Offset Y positions
        glVertex2i(x1 + 13, 440);
        glVertex2i(x1 + 13, 425);
        glVertex2i(x1, 425);
        glEnd();
    }

    // Draw windows 4-6 (vertical windows)
    for (int i = 0; i < 3; ++i) {
        int x1 = 126 + (i * 20); // Offset X position for each window
        glBegin(GL_QUADS);
        glVertex2i(x1, 415); // Offset Y positions
        glVertex2i(x1 + 13, 415);
        glVertex2i(x1 + 13, 400);
        glVertex2i(x1, 400);
        glEnd();
    }

    // Draw windows 7-9 (vertical windows)
    for (int i = 0; i < 3; ++i) {
        int x1 = 126 + (i * 20); // Offset X position for each window
        glBegin(GL_QUADS);
        glVertex2i(x1, 390); // Offset Y positions
        glVertex2i(x1 + 13, 390);
        glVertex2i(x1 + 13, 375);
        glVertex2i(x1, 375);
        glEnd();
    }
}

void DayBuilding3_S() //DayBuilding3
{
    if (isNight_S) {
        glColor3ub(120, 120, 50);
    } else {
        glColor3ub(200, 200, 0);
    }
    glBegin(GL_QUADS);
    glVertex2i(200, 220);
    glVertex2i(216, 220);
    glVertex2i(216, 460);
    glVertex2i(200, 460);
    glEnd();

    // Body
    if (isNight_S) {
        glColor3ub(150, 150, 50); // Darker building
    } else {
        glColor3ub(250, 250, 0);
    }
    glBegin(GL_QUADS);
    glVertex2i(216, 220);
    glVertex2i(289, 220);
    glVertex2i(289, 460);
    glVertex2i(216, 460);
    glEnd();

    // Loop for drawing windows 1-9 (positioned similarly)
    if (isNight_S) {
        glColor3ub(255, 233, 100); // Darker building
    } else {
        glColor3ub(100, 70, 255);
    }

    // Draw windows 1-3 (vertical windows)
    for (int i = 0; i < 3; ++i) {
        int x1 = 227 + (i * 20); // X position for each window
        glBegin(GL_QUADS);
        glVertex2i(x1, 440);
        glVertex2i(x1 + 13, 440);
        glVertex2i(x1 + 13, 425);
        glVertex2i(x1, 425);
        glEnd();
    }

    // Draw windows 4-6 (vertical windows)
    for (int i = 0; i < 3; ++i) {
        int x1 = 227 + (i * 20); // X position for each window
        glBegin(GL_QUADS);
        glVertex2i(x1, 415);
        glVertex2i(x1 + 13, 415);
        glVertex2i(x1 + 13, 400);
        glVertex2i(x1, 400);
        glEnd();
    }

    // Draw windows 7-9 (vertical windows)
    for (int i = 0; i < 3; ++i) {
        int x1 = 227 + (i * 20); // X position for each window
        glBegin(GL_QUADS);
        glVertex2i(x1, 390);
        glVertex2i(x1 + 13, 390);
        glVertex2i(x1 + 13, 375);
        glVertex2i(x1, 375);
        glEnd();
    }
}

void DayBuilding4_S() //DayBuilding4
{
    // Side pillar
    if (isNight_S) {
        glColor3ub(100, 45, 0); // Darker building
    } else {
        glColor3ub(195, 90, 0);
    }
    glBegin(GL_QUADS);
    glVertex2i(300, 220);
    glVertex2i(320, 220);
    glVertex2i(320, 460);
    glVertex2i(300, 440);
    glEnd();

    // Body
    if (isNight_S) {
        glColor3ub(120, 70, 10);
    } else {
        glColor3ub(255, 140, 0);
    }
    glBegin(GL_QUADS);
    glVertex2i(320, 220);
    glVertex2i(375, 220);
    glVertex2i(375, 460);
    glVertex2i(320, 460);
    glEnd();

    int xStart = 328, yStart = 420;
    int Width = 10, Height = 10;
    int Spacing = 15; // Space between windows

    // Loop through all window positions (21 windows)
    for (int i = 0; i < 21; ++i)
    {
        int xPos = xStart + (i % 3) * Spacing; // 3 windows per row
        int yPos = yStart - (i / 3) * Spacing;

        if (isNight_S) {
            glColor3ub(255, 233, 100); // Darker building
        }   else {
            glColor3ub(100, 70, 255);
        }
        glBegin(GL_QUADS);
        glVertex2i(xPos, yPos);
        glVertex2i(xPos + Width, yPos);
        glVertex2i(xPos + Width, yPos + Height);
        glVertex2i(xPos, yPos + Height);
        glEnd();
    }
}

void StationaryShop()
{
    //Ground
    if (isNight_S) {
        glColor3ub(30, 30, 30);
    } else {
        glColor3ub(0, 0, 0);
    }
    glBegin(GL_QUADS);
    glVertex2i(5, 140);
    glVertex2i(375, 140);
    glVertex2i(375, 145);
    glVertex2i(5, 145);
    glEnd();

    //Body
    if (isNight_S) {
        glColor3ub(80, 50, 20);
    } else {
        glColor3ub(251, 176, 59);
    }
    glBegin(GL_QUADS);
    glVertex2i(10, 145);
    glVertex2i(370, 145);
    glVertex2i(370, 350);
    glVertex2i(10, 350);
    glEnd();

    // Lower Round
    if (isNight_S) {
        glColor3ub(100, 60, 30);
    } else {
        glColor3ub(190, 143, 69);
    }
    glBegin(GL_QUADS);
    glVertex2i(4, 220);
    glVertex2i(380, 220);
    glVertex2i(380, 260);
    glVertex2i(4, 260);
    glEnd();

    // Round Angle 1
    if (isNight_S) {
        glColor3ub(100, 60, 30);
    } else {
        glColor3ub(190, 143, 69);
    }
    glBegin(GL_TRIANGLES);
    glVertex2i(4, 220);
    glVertex2i(10, 215);
    glVertex2i(10, 220);
    glEnd();

    // Round Angle 2
    glColor3ub(190, 143, 69);
    glBegin(GL_TRIANGLES);
    glVertex2i(370, 332);
    glVertex2i(380, 340);
    glVertex2i(370, 340);
    glEnd();

    // Upper Left Window Bar
    if (isNight_S) {
        glColor3ub(30, 30, 30);
    } else {
        glColor3ub(0, 0, 0);
    }
    glBegin(GL_QUADS);
    glVertex2i(20, 280);
    glVertex2i(80, 280);
    glVertex2i(80, 325);
    glVertex2i(20, 325);
    glEnd();

    // Upper Left Window Glass
    if (isNight_S) {
        glColor3ub(255, 220, 120);
    } else {
        glColor3ub(221, 241, 250);
    }
    glBegin(GL_QUADS);
    glVertex2i(25, 285);
    glVertex2i(75, 285);
    glVertex2i(75, 320);
    glVertex2i(25, 320);
    glEnd();

    // Upper Middle Window Bar
    if (isNight_S) {
        glColor3ub(30, 30, 30);
    } else {
        glColor3ub(0, 0, 0);
    }
    glBegin(GL_QUADS);
    glVertex2i(150, 280);
    glVertex2i(210, 280);
    glVertex2i(210, 325);
    glVertex2i(150, 325);
    glEnd();

    // Upper Middle Window Glass
    if (isNight_S) {
        glColor3ub(255, 220, 120);
    } else {
        glColor3ub(221, 241, 250);
    }
    glBegin(GL_QUADS);
    glVertex2i(155, 285);
    glVertex2i(205, 285);
    glVertex2i(205, 320);
    glVertex2i(155, 320);
    glEnd();

    // Upper Right Window Bar
    if (isNight_S) {
        glColor3ub(30, 30, 30);
    } else {
        glColor3ub(0, 0, 0);
    }
    glBegin(GL_QUADS);
    glVertex2i(280, 280);
    glVertex2i(340, 280);
    glVertex2i(340, 325);
    glVertex2i(280, 325);
    glEnd();

    // Upper Right Window Glass
    if (isNight_S) {
        glColor3ub(255, 220, 120);
    } else {
        glColor3ub(221, 241, 250);
    }
    glBegin(GL_QUADS);
    glVertex2i(285, 285);
    glVertex2i(335, 285);
    glVertex2i(335, 320);
    glVertex2i(285, 320);
    glEnd();

    /*------------Middle Round Design-------------*/
    //1st
    glColor3ub(194, 39, 45);
    glBegin(GL_QUADS);
    glVertex2i(110, 215);
    glVertex2i(120, 215);
    glVertex2i(120, 260);
    glVertex2i(110, 260);
    glEnd();

    glColor3ub(117, 12, 16);
    glBegin(GL_TRIANGLES);
    glVertex2i(110, 215);
    glVertex2i(120, 215);
    glVertex2i(115, 210);
    glEnd();

    //2nd
    glColor3ub(230, 230, 230);
    glBegin(GL_QUADS);
    glVertex2i(120, 215);
    glVertex2i(130, 215);
    glVertex2i(130, 260);
    glVertex2i(120, 260);
    glEnd();

    glColor3ub(204, 204, 204);
    glBegin(GL_TRIANGLES);
    glVertex2i(120, 215);
    glVertex2i(130, 215);
    glVertex2i(125, 210);
    glEnd();

    //3rd
    glColor3ub(194, 39, 45);
    glBegin(GL_QUADS);
    glVertex2i(130, 215);
    glVertex2i(140, 215);
    glVertex2i(140, 260);
    glVertex2i(130, 260);
    glEnd();

    glColor3ub(117, 12, 16);
    glBegin(GL_TRIANGLES);
    glVertex2i(130, 215);
    glVertex2i(140, 215);
    glVertex2i(135, 210);
    glEnd();

    //4th
    glColor3ub(230, 230, 230);
    glBegin(GL_QUADS);
    glVertex2i(140, 215);
    glVertex2i(150, 215);
    glVertex2i(150, 260);
    glVertex2i(140, 260);
    glEnd();

    glColor3ub(204, 204, 204);
    glBegin(GL_TRIANGLES);
    glVertex2i(140, 215);
    glVertex2i(150, 215);
    glVertex2i(145, 210);
    glEnd();

    //5th
    glColor3ub(194, 39, 45);
    glBegin(GL_QUADS);
    glVertex2i(150, 215);
    glVertex2i(160, 215);
    glVertex2i(160, 260);
    glVertex2i(150, 260);
    glEnd();

    glColor3ub(117, 12, 16);
    glBegin(GL_TRIANGLES);
    glVertex2i(150, 215);
    glVertex2i(160, 215);
    glVertex2i(155, 210);
    glEnd();

    //6th
    glColor3ub(194, 39, 45);
    glBegin(GL_QUADS);
    glVertex2i(195, 215);
    glVertex2i(205, 215);
    glVertex2i(205, 260);
    glVertex2i(195, 260);
    glEnd();

    glColor3ub(117, 12, 16);
    glBegin(GL_TRIANGLES);
    glVertex2i(195, 215);
    glVertex2i(205, 215);
    glVertex2i(200, 210);
    glEnd();

    //7th
    glColor3ub(230, 230, 230);
    glBegin(GL_QUADS);
    glVertex2i(205, 215);
    glVertex2i(215, 215);
    glVertex2i(215, 260);
    glVertex2i(205, 260);
    glEnd();

    glColor3ub(204, 204, 204);
    glBegin(GL_TRIANGLES);
    glVertex2i(205, 215);
    glVertex2i(215, 215);
    glVertex2i(210, 210);
    glEnd();

    //8th
    glColor3ub(194, 39, 45);
    glBegin(GL_QUADS);
    glVertex2i(215, 215);
    glVertex2i(225, 215);
    glVertex2i(225, 260);
    glVertex2i(215, 260);
    glEnd();

    glColor3ub(117, 12, 16);
    glBegin(GL_TRIANGLES);
    glVertex2i(215, 215);
    glVertex2i(225, 215);
    glVertex2i(220, 210);
    glEnd();

    //9th
    glColor3ub(230, 230, 230);
    glBegin(GL_QUADS);
    glVertex2i(225, 215);
    glVertex2i(235, 215);
    glVertex2i(235, 260);
    glVertex2i(225, 260);
    glEnd();

    glColor3ub(204, 204, 204);
    glBegin(GL_TRIANGLES);
    glVertex2i(225, 215);
    glVertex2i(235, 215);
    glVertex2i(230, 210);
    glEnd();

    //10th
    glColor3ub(194, 39, 45);
    glBegin(GL_QUADS);
    glVertex2i(235, 215);
    glVertex2i(245, 215);
    glVertex2i(245, 260);
    glVertex2i(235, 260);
    glEnd();

    glColor3ub(117, 12, 16);
    glBegin(GL_TRIANGLES);
    glVertex2i(235, 215);
    glVertex2i(245, 215);
    glVertex2i(240, 210);
    glEnd();
}

void Shade()//BuildingShade
{
    //Shade 1
    if (isNight_S) {
        glColor3ub(50, 60, 65);
    } else {
        glColor3ub(195, 203, 200);
    }
    glBegin(GL_POLYGON);
    glVertex2i(400, 150);
    glVertex2i(470, 150);
    glVertex2i(470, 500);
    glVertex2i(460, 500);
    glVertex2i(400, 550);
    glEnd();

    //Shade 2
    if (isNight_S) {
        glColor3ub(50, 60, 65);
    } else {
        glColor3ub(195, 203, 200);
    }
    glBegin(GL_POLYGON);
    glVertex2i(480, 150);
    glVertex2i(530, 150);
    glVertex2i(530, 450);
    glVertex2i(550, 450);
    glVertex2i(480, 500);
    glEnd();

    //Shade 3 piller
    if (isNight_S) {
        glColor3ub(50, 60, 65);
    } else {
        glColor3ub(195, 203, 200);
    }
    glBegin(GL_QUADS);
    glVertex2i(540, 300);
    glVertex2i(560, 300);
    glVertex2i(560, 500);
    glVertex2i(540, 500);
    glEnd();

    //Shade 3
    if (isNight_S) {
        glColor3ub(50, 60, 65);
    } else {
        glColor3ub(195, 203, 200);
    }
    glBegin(GL_POLYGON);
    glVertex2i(560, 150);
    glVertex2i(620, 150);
    glVertex2i(620, 460);
    glVertex2i(600, 480);
    glVertex2i(600, 500);
    glVertex2i(560, 500);
    glEnd();

    //Shade 4
    if (isNight_S) {
        glColor3ub(50, 60, 65);
    } else {
        glColor3ub(195, 203, 200);
    }
    glBegin(GL_POLYGON);
    glVertex2i(560, 150);
    glVertex2i(620, 150);
    glVertex2i(620, 460);
    glVertex2i(600, 480);
    glVertex2i(600, 500);
    glVertex2i(560, 500);
    glEnd();

    //Shade 5 PILLER
    if (isNight_S) {
        glColor3ub(40, 50, 55);
    } else {
        glColor3ub(151, 163, 151);
    }
    glBegin(GL_QUADS);
    glVertex2i(640, 145);
    glVertex2i(660, 145);
    glVertex2i(660, 460);
    glVertex2i(640, 460);
    glEnd();

    //Shade 5
    if (isNight_S) {
        glColor3ub(50, 60, 65);
    } else {
        glColor3ub(195, 203, 200);
    }
    glBegin(GL_POLYGON);
    glVertex2i(660, 150);
    glVertex2i(760, 150);
    glVertex2i(760, 460);
    glVertex2i(750, 500);
    glVertex2i(700, 500);
    glVertex2i(700, 460);
    glVertex2i(660, 460);
    glEnd();
}

void School() //SchoolBuilding  
{
    //Body
    if (isNight_S) {
        glColor3ub(120, 65, 15);
    } else {
        glColor3ub (246, 130, 31);
    }
    glBegin(GL_QUADS);
    glVertex2i(400, 145);
    glVertex2i(700, 145);
    glVertex2i(700, 300);
    glVertex2i(400, 300);
    glEnd();

    //Roof Shade
    if (isNight_S) {
        glColor3ub(50, 50, 120);
    } else {
        glColor3ub (120, 120, 255);
    }
    glBegin(GL_QUADS);
    glVertex2i(390, 290);
    glVertex2i(710, 290);
    glVertex2i(700, 350);
    glVertex2i(400, 350);
    glEnd();

    //Roof Door Shade
    if (isNight_S) {
        glColor3ub(0, 50, 30);
    } else {
        glColor3ub(4, 77, 53);
    }
    glBegin(GL_POLYGON);
    glVertex2i(490, 305);
    glVertex2i(610, 305);
    glVertex2i(610, 315);
    glVertex2i(550, 360);
    glVertex2i(490, 315);
    glEnd();

    //Door Shade
    if (isNight_S) {
        glColor3ub(100, 75, 15);
    } else {
        glColor3ub (252, 176, 31);
    }
    glBegin(GL_POLYGON);
    glVertex2i(500, 145);
    glVertex2i(600, 145);
    glVertex2i(600, 310);
    glVertex2i(550, 330);
    glVertex2i(500, 310);
    glEnd();

    //Door Body
    if (isNight_S) {
        glColor3ub(60, 30, 35);
    } else {
        glColor3ub (96, 45, 48);
    }
    glBegin(GL_QUADS);
    glVertex2i(520, 145);
    glVertex2i(580, 145);
    glVertex2i(580, 220);
    glVertex2i(520, 220);
    glEnd();

    //Door Left Side
    if (isNight_S) {
        glColor3ub(80, 35, 30);
    } else {
        glColor3ub (119, 49, 41);
    }
    glBegin(GL_QUADS);
    glVertex2i(525, 145);
    glVertex2i(548, 145);
    glVertex2i(548, 215);
    glVertex2i(525, 215);
    glEnd();

    //Door Right Side
    if (isNight_S) {
        glColor3ub(80, 35, 30);
    } else {
        glColor3ub (119, 49, 41);
    }
    glBegin(GL_QUADS);
    glVertex2i(552, 145);
    glVertex2i(575, 145);
    glVertex2i(575, 215);
    glVertex2i(552, 215);
    glEnd();

    //Window Body
    if (isNight_S) {
        glColor3ub(80, 80, 80);
    } else {
        glColor3ub (255, 255, 255);
    }
    glBegin(GL_QUADS);
    glVertex2i(520, 250);
    glVertex2i(580, 250);
    glVertex2i(580, 300);
    glVertex2i(520, 300);
    glEnd();

    //Window Left Down
    if (isNight_S) {
        glColor3ub(70, 100, 120);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(523, 255);
    glVertex2i(547, 255);
    glVertex2i(547, 275);
    glVertex2i(523, 275);
    glEnd();

    //Window Right Down
    if (isNight_S) {
        glColor3ub(70, 100, 120);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(553, 255);
    glVertex2i(577, 255);
    glVertex2i(577, 275);
    glVertex2i(553, 275);
    glEnd();

    //Window Left Up
    if (isNight_S) {
        glColor3ub(70, 100, 120);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(523, 280);
    glVertex2i(547, 280);
    glVertex2i(547, 295);
    glVertex2i(523, 295);
    glEnd();

    //Window Right Up
    if (isNight_S) {
        glColor3ub(70, 100, 120);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(553, 280);
    glVertex2i(577, 280);
    glVertex2i(577, 295);
    glVertex2i(553, 295);
    glEnd();

    /*--------------Window Frame Part----------------*/

    //Window Body Left Down
    if (isNight_S) {
        glColor3ub(80, 80, 80);
    } else {
        glColor3ub (255, 255, 255);
    }
    glBegin(GL_QUADS);
    glVertex2i(408, 155);
    glVertex2i(442, 155);
    glVertex2i(442, 205);
    glVertex2i(408, 205);
    glEnd();

    //Window Body Right Down
    if (isNight_S) {
        glColor3ub(80, 80, 80);
    } else {
        glColor3ub (255, 255, 255);
    }
    glBegin(GL_QUADS);
    glVertex2i(458, 155);
    glVertex2i(492, 155);
    glVertex2i(492, 205);
    glVertex2i(458, 205);
    glEnd();

    //Window Body Left, Left Up
    if (isNight_S) {
        glColor3ub(80, 80, 80);
    } else {
        glColor3ub (255, 255, 255);
    }
    glBegin(GL_QUADS);
    glVertex2i(408, 220);
    glVertex2i(442, 220);
    glVertex2i(442, 270);
    glVertex2i(408, 270);
    glEnd();

    //Window Body Right, Right Up
    if (isNight_S) {
        glColor3ub(80, 80, 80);
    } else {
        glColor3ub (255, 255, 255);
    }
    glBegin(GL_QUADS);
    glVertex2i(458, 220);
    glVertex2i(492, 220);
    glVertex2i(492, 270);
    glVertex2i(458, 270);
    glEnd();

    //Window Body Right, Left Down
    if (isNight_S) {
        glColor3ub(80, 80, 80);
    } else {
        glColor3ub (255, 255, 255);
    }
    glBegin(GL_QUADS);
    glVertex2i(608, 155);
    glVertex2i(642, 155);
    glVertex2i(642, 205);
    glVertex2i(608, 205);
    glEnd();

    //Window Body Right, Right Down
    if (isNight_S) {
        glColor3ub(80, 80, 80);
    } else {
        glColor3ub (255, 255, 255);
    }
    glBegin(GL_QUADS);
    glVertex2i(658, 155);
    glVertex2i(692, 155);
    glVertex2i(692, 205);
    glVertex2i(658, 205);
    glEnd();

    //Window Body Left, Left Up
    if (isNight_S) {
        glColor3ub(80, 80, 80);
    } else {
        glColor3ub (255, 255, 255);
    }
    glBegin(GL_QUADS);
    glVertex2i(608, 220);
    glVertex2i(642, 220);
    glVertex2i(642, 270);
    glVertex2i(608, 270);
    glEnd();

    //Window Body Right, Right Up
    if (isNight_S) {
        glColor3ub(80, 80, 80);
    } else {
        glColor3ub (255, 255, 255);
    }
    glBegin(GL_QUADS);
    glVertex2i(658, 220);
    glVertex2i(692, 220);
    glVertex2i(692, 270);
    glVertex2i(658, 270);
    glEnd();

    /*------------Glass Part-------------*/

    // Glass Left, Left Down 1
    if (isNight_S) {
        glColor3ub(70, 100, 120);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(413, 160);
    glVertex2i(437, 160);
    glVertex2i(437, 175);
    glVertex2i(413, 175);
    glEnd();

    // Glass Left, Left Down 2
    if (isNight_S) {
        glColor3ub(70, 100, 120);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(413, 185);
    glVertex2i(437, 185);
    glVertex2i(437, 200);
    glVertex2i(413, 200);
    glEnd();

    // Glass Left, Right Down 1
    if (isNight_S) {
        glColor3ub(70, 100, 120);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(463, 160);
    glVertex2i(487, 160);
    glVertex2i(487, 175);
    glVertex2i(463, 175);
    glEnd();

    // Glass Left, Right Down 2
    if (isNight_S) {
        glColor3ub(70, 100, 120);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(463, 185);
    glVertex2i(487, 185);
    glVertex2i(487, 200);
    glVertex2i(463, 200);
    glEnd();

    //Glass Left, Left Up 1
    if (isNight_S) {
        glColor3ub(70, 100, 120);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(413, 225);
    glVertex2i(437, 225);
    glVertex2i(437, 240);
    glVertex2i(413, 240);
    glEnd();

    //Glass Left, Left Up 2
    if (isNight_S) {
        glColor3ub(70, 100, 120);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(413, 250);
    glVertex2i(437, 250);
    glVertex2i(437, 265);
    glVertex2i(413, 265);
    glEnd();

    // Glass Left, Right Up 2
    if (isNight_S) {
        glColor3ub(70, 100, 120);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(463, 225);
    glVertex2i(487, 225);
    glVertex2i(487, 240);
    glVertex2i(463, 240);
    glEnd();

    // Glass Left, Right Up 2
    if (isNight_S) {
        glColor3ub(70, 100, 120);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(463, 250);
    glVertex2i(487, 250);
    glVertex2i(487, 265);
    glVertex2i(463, 265);
    glEnd();

    /*-------------------Glass Right Part----------------*/

    //Window Body Right, Left Down 1
    if (isNight_S) {
        glColor3ub(70, 100, 120);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(613, 160);
    glVertex2i(637, 160);
    glVertex2i(637, 175);
    glVertex2i(613, 175);
    glEnd();

    //Window Body Right, Left Down 2
    if (isNight_S) {
        glColor3ub(70, 100, 120);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(613, 185);
    glVertex2i(637, 185);
    glVertex2i(637, 200);
    glVertex2i(613, 200);
    glEnd();

    //Window Body Right, Right Down 1
    if (isNight_S) {
        glColor3ub(70, 100, 120);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(663, 160);
    glVertex2i(687, 160);
    glVertex2i(687, 175);
    glVertex2i(663, 175);
    glEnd();

    //Window Body Right, Right Down 2
    if (isNight_S) {
        glColor3ub(70, 100, 120);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(663, 185);
    glVertex2i(687, 185);
    glVertex2i(687, 200);
    glVertex2i(663, 200);
    glEnd();

    //Glass Left, Left Up 1
    if (isNight_S) {
        glColor3ub(70, 100, 120);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(613, 225);
    glVertex2i(637, 225);
    glVertex2i(637, 240);
    glVertex2i(613, 240);
    glEnd();

    //Glass Right, Left Up 2
    if (isNight_S) {
        glColor3ub(70, 100, 120);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(613, 250);
    glVertex2i(637, 250);
    glVertex2i(637, 265);
    glVertex2i(613, 265);
    glEnd();

    //Glass Right, Right Up 1
    if (isNight_S) {
        glColor3ub(70, 100, 120);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(663, 225);
    glVertex2i(687, 225);
    glVertex2i(687, 240);
    glVertex2i(663, 240);
    glEnd();

    //Glass Right, Right Up 2
    if (isNight_S) {
        glColor3ub(70, 100, 120);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(663, 250);
    glVertex2i(687, 250);
    glVertex2i(687, 265);
    glVertex2i(663, 265);
    glEnd();
}

void College() //CollegeBuilding
{
    //Body
    if (isNight_S) {
        glColor3ub(80, 10, 15);
    } else {
        glColor3ub(160, 12, 16);
    }
    glBegin(GL_QUADS);
    glVertex2i(730, 170);
    glVertex2i(1180, 170);
    glVertex2i(1180, 320);
    glVertex2i(730, 320);
    glEnd();

    //Upper Frame 1
    if (isNight_S) {
        glColor3ub(50, 30, 30);
    } else {
        glColor3ub(95, 55, 55);
    }
    glBegin(GL_QUADS);
    glVertex2i(720, 310);
    glVertex2i(1190, 310);
    glVertex2i(1190, 320);
    glVertex2i(720, 320);
    glEnd();

    //Roof 1
    if (isNight_S) {
        glColor3ub(2, 15, 50);
    } else {
        glColor3ub(5, 30, 92);
    }
    glBegin(GL_QUADS);
    glVertex2i(720, 320);
    glVertex2i(1190, 320);
    glVertex2i(1110, 340);
    glVertex2i(800, 340);
    glEnd();

    //2nd Body
    if (isNight_S) {
        glColor3ub(80, 10, 15);
    } else {
        glColor3ub(160, 12, 16);
    }
    glBegin(GL_QUADS);
    glVertex2i(810, 340);
    glVertex2i(1100, 340);
    glVertex2i(1100, 400);
    glVertex2i(810, 400);
    glEnd();

    //Upper Frame 2
    if (isNight_S) {
        glColor3ub(50, 30, 30);
    } else {
        glColor3ub(95, 55, 55);
    }
    glBegin(GL_QUADS);
    glVertex2i(800, 390);
    glVertex2i(1110, 390);
    glVertex2i(1110, 400);
    glVertex2i(800, 400);
    glEnd();

    //Roof 2
    if (isNight_S) {
        glColor3ub(2, 15, 50);
    } else {
        glColor3ub(5, 30, 92);
    }
    glBegin(GL_QUADS);
    glVertex2i(800, 400);
    glVertex2i(1110, 400);
    glVertex2i(1050, 420);
    glVertex2i(860, 420);
    glEnd();

    // Gate
    if (isNight_S) {
        glColor3ub(180, 130, 40);
    } else {
        glColor3ub(251, 176, 59);
    }
    glBegin(GL_POLYGON);
    glVertex2i(860, 170);
    glVertex2i(1040, 170);
    glVertex2i(1040, 320);
    glVertex2i(950, 350);
    glVertex2i(860, 320);
    glEnd();

    /*----------Window Frame Left----------*/

    //Window Body Left Down
    if (isNight_S) {
        glColor3ub(50, 30, 30);
    } else {
        glColor3ub (95, 55, 55);
    }
    glBegin(GL_QUADS);
    glVertex2i(740, 180);
    glVertex2i(780, 180);
    glVertex2i(780, 230);
    glVertex2i(740, 230);
    glEnd();

    //Window Body Right Down
    if (isNight_S) {
        glColor3ub(50, 30, 30);
    } else {
        glColor3ub (95, 55, 55);
    }
    glBegin(GL_QUADS);
    glVertex2i(810, 180);
    glVertex2i(850, 180);
    glVertex2i(850, 230);
    glVertex2i(810, 230);
    glEnd();

    //Window Body Left Up
    if (isNight_S) {
        glColor3ub(50, 30, 30);
    } else {
        glColor3ub (95, 55, 55);
    }
    glBegin(GL_QUADS);
    glVertex2i(740, 240);
    glVertex2i(780, 240);
    glVertex2i(780, 290);
    glVertex2i(740, 290);
    glEnd();

    //Window Body Right Up
    if (isNight_S) {
        glColor3ub(50, 30, 30);
    } else {
        glColor3ub (95, 55, 55);
    }
    glBegin(GL_QUADS);
    glVertex2i(810, 240);
    glVertex2i(850, 240);
    glVertex2i(850, 290);
    glVertex2i(810, 290);
    glEnd();

    /*----------Window Frame Right----------*/
    //Window Body Left  Down
    if (isNight_S) {
        glColor3ub(50, 30, 30);
    } else {
        glColor3ub (95, 55, 55);
    }
    glBegin(GL_QUADS);
    glVertex2i(1050, 180);
    glVertex2i(1090, 180);
    glVertex2i(1090, 230);
    glVertex2i(1050, 230);
    glEnd();

    //Window Body Right Down
    if (isNight_S) {
        glColor3ub(50, 30, 30);
    } else {
        glColor3ub (95, 55, 55);
    }
    glBegin(GL_QUADS);
    glVertex2i(1120, 180);
    glVertex2i(1160, 180);
    glVertex2i(1160, 230);
    glVertex2i(1120, 230);
    glEnd();

    //Window Body Left Up
    if (isNight_S) {
        glColor3ub(50, 30, 30);
    } else {
        glColor3ub (95, 55, 55);
    }
    glBegin(GL_QUADS);
    glVertex2i(1050, 240);
    glVertex2i(1090, 240);
    glVertex2i(1090, 290);
    glVertex2i(1050, 290);
    glEnd();

    //Window Body Right Up
    if (isNight_S) {
        glColor3ub(50, 30, 30);
    } else {
        glColor3ub (95, 55, 55);
    }
    glBegin(GL_QUADS);
    glVertex2i(1120, 240);
    glVertex2i(1160, 240);
    glVertex2i(1160, 290);
    glVertex2i(1120, 290);
    glEnd();

    /*-------------Glass Part Left--------------*/
    // Glass 1
    if (isNight_S) {
        glColor3ub (200, 170, 50);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(745, 185);
    glVertex2i(775, 185);
    glVertex2i(775, 200);
    glVertex2i(745, 200);
    glEnd();

    // Glass 2
    if (isNight_S) {
        glColor3ub (200, 170, 50);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(745, 210);
    glVertex2i(775, 210);
    glVertex2i(775, 225);
    glVertex2i(745, 225);
    glEnd();

    // Glass 3
    if (isNight_S) {
        glColor3ub (200, 170, 50);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(815, 185);
    glVertex2i(845, 185);
    glVertex2i(845, 200);
    glVertex2i(815, 200);
    glEnd();

    // Glass 4
    if (isNight_S) {
        glColor3ub (200, 170, 50);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(815, 210);
    glVertex2i(845, 210);
    glVertex2i(845, 225);
    glVertex2i(815, 225);
    glEnd();

    // Glass 5
    if (isNight_S) {
        glColor3ub (200, 170, 50);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(745, 245);
    glVertex2i(775, 245);
    glVertex2i(775, 260);
    glVertex2i(745, 260);
    glEnd();

    // Glass 6
    if (isNight_S) {
        glColor3ub (200, 170, 50);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(745, 270);
    glVertex2i(775, 270);
    glVertex2i(775, 285);
    glVertex2i(745, 285);
    glEnd();

    // Glass 7
    if (isNight_S) {
        glColor3ub (200, 170, 50);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(815, 245);
    glVertex2i(845, 245);
    glVertex2i(845, 260);
    glVertex2i(815, 260);
    glEnd();

    // Glass 8
    if (isNight_S) {
        glColor3ub (200, 170, 50);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(815, 270);
    glVertex2i(845, 270);
    glVertex2i(845, 285);
    glVertex2i(815, 285);
    glEnd();

    /*-------------Glass Part Right--------------*/
    // Glass 1
    if (isNight_S) {
        glColor3ub (200, 170, 50);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(1055, 185);
    glVertex2i(1085, 185);
    glVertex2i(1085, 200);
    glVertex2i(1055, 200);
    glEnd();

    // Glass 2
    if (isNight_S) {
        glColor3ub (200, 170, 50);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(1055, 210);
    glVertex2i(1085, 210);
    glVertex2i(1085, 225);
    glVertex2i(1055, 225);
    glEnd();

    // Glass 3
    if (isNight_S) {
        glColor3ub (200, 170, 50);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(1125, 185);
    glVertex2i(1155, 185);
    glVertex2i(1155, 200);
    glVertex2i(1125, 200);
    glEnd();

    // Glass 4
    if (isNight_S) {
        glColor3ub (200, 170, 50);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(1125, 210);
    glVertex2i(1155, 210);
    glVertex2i(1155, 225);
    glVertex2i(1125, 225);
    glEnd();

    // Glass 5
    if (isNight_S) {
        glColor3ub (200, 170, 50);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(1055, 245);
    glVertex2i(1085, 245);
    glVertex2i(1085, 260);
    glVertex2i(1055, 260);
    glEnd();

    // Glass 6
    if (isNight_S) {
        glColor3ub (200, 170, 50);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(1055, 270);
    glVertex2i(1085, 270);
    glVertex2i(1085, 285);
    glVertex2i(1055, 285);
    glEnd();

    // Glass 7
    if (isNight_S) {
        glColor3ub (200, 170, 50);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(1125, 245);
    glVertex2i(1155, 245);
    glVertex2i(1155, 260);
    glVertex2i(1125, 260);
    glEnd();

    // Glass 8
    if (isNight_S) {
        glColor3ub (200, 170, 50);
    } else {
        glColor3ub (127, 186, 204);
    }
    glBegin(GL_QUADS);
    glVertex2i(1125, 270);
    glVertex2i(1155, 270);
    glVertex2i(1155, 285);
    glVertex2i(1125, 285);
    glEnd();

    /*---------Door-----------*/
    //Door Body
    if (isNight_S) {
        glColor3ub(50, 20, 22);
    } else {
        glColor3ub (96, 45, 48);
    }
    glBegin(GL_QUADS);
    glVertex2i(920, 170);
    glVertex2i(980, 170);
    glVertex2i(980, 245);
    glVertex2i(920, 245);
    glEnd();

    //Door Left Side
    if (isNight_S) {
        glColor3ub(90, 40, 35);
    } else {
        glColor3ub (119, 49, 41);
    }
    glBegin(GL_QUADS);
    glVertex2i(925, 170);
    glVertex2i(948, 170);
    glVertex2i(948, 240);
    glVertex2i(925, 240);
    glEnd();

    //Door Right Side
    if (isNight_S) {
        glColor3ub(90, 40, 35);
    } else {
        glColor3ub (119, 49, 41);
    }
    glBegin(GL_QUADS);
    glVertex2i(952, 170);
    glVertex2i(975, 170);
    glVertex2i(975, 240);
    glVertex2i(952, 240);
    glEnd();

    /*----------- Stairs-----------*/
    if (isNight_S) {
        glColor3ub(40, 40, 40);
    } else {
        glColor3ub (169, 169, 169);
    }
    glBegin(GL_QUADS);
    glVertex2i(900, 160);
    glVertex2i(1000, 160);
    glVertex2i(980, 170);
    glVertex2i(920, 170);
    glEnd();

    if (isNight_S) {
        glColor3ub(40, 40, 40);
    } else {
        glColor3ub (169, 169, 169);
    }
    glBegin(GL_QUADS);
    glVertex2i(880, 150);
    glVertex2i(1020, 150);
    glVertex2i(995, 160);
    glVertex2i(905, 160);
    glEnd();

    if (isNight_S) {
        glColor3ub(40, 40, 40);
    } else {
        glColor3ub (169, 169, 169);
    }
    glBegin(GL_QUADS);
    glVertex2i(860, 140);
    glVertex2i(1040, 140);
    glVertex2i(1015, 150);
    glVertex2i(885, 150);
    glEnd();

    if (isNight_S) {
        glColor3ub(40, 40, 40);
    } else {
        glColor3ub (169, 169, 169);
    }
    glBegin(GL_QUADS);
    glVertex2i(840, 130);
    glVertex2i(1060, 130);
    glVertex2i(1035, 140);
    glVertex2i(865, 140);
    glEnd();

    if (isNight_S) {
        glColor3ub(40, 40, 40);
    } else {
        glColor3ub (169, 169, 169);
    }
    glBegin(GL_QUADS);
    glVertex2i(820, 120);
    glVertex2i(1080, 120);
    glVertex2i(1055, 130);
    glVertex2i(845, 130);
    glEnd();
}

void Tree_S() //4Tress
{
    //Body
    if (isNight_S) {
        glColor3ub(50, 18, 6);
    } else {
        glColor3ub(132, 36, 12);
    }
    glBegin(GL_QUADS);
    glVertex2i(20, 120);
    glVertex2i(30, 120);
    glVertex2i(30, 150);
    glVertex2i(20, 150);
    glEnd();

    //Grass 1
    if (isNight_S) {
        glColor3ub(28, 68, 22);
    } else {
        glColor3ub(78, 148, 45);
    }
    glBegin(GL_TRIANGLES);
    glVertex2i(0, 135);
    glVertex2i(50, 140);
    glVertex2i(20, 185);
    glEnd();

    //Grass 2
    if (isNight_S) {
        glColor3ub(14, 59, 17);
    } else {
        glColor3ub(39, 118, 37);
    }
    glBegin(GL_TRIANGLES);
    glVertex2i(0, 160);
    glVertex2i(50, 160);
    glVertex2i(20, 210);
    glEnd();

    //Body
    if (isNight_S) {
        glColor3ub(50, 18, 6);
    } else {
        glColor3ub(132, 36, 12);
    }
    glBegin(GL_QUADS);
    glVertex2i(390, 120);
    glVertex2i(400, 120);
    glVertex2i(400, 150);
    glVertex2i(390, 150);
    glEnd();

    //Grass 1
    if (isNight_S) {
        glColor3ub(28, 68, 22);
    } else {
        glColor3ub(78, 148, 45);
    }
    glBegin(GL_TRIANGLES);
    glVertex2i(370, 135);
    glVertex2i(420, 140);
    glVertex2i(390, 185);
    glEnd();

    //Grass 2
    if (isNight_S) {
        glColor3ub(14, 59, 17);
    } else {
        glColor3ub(39, 118, 37);
    }
    glBegin(GL_TRIANGLES);
    glVertex2i(370, 160);
    glVertex2i(420, 160);
    glVertex2i(390, 210);
    glEnd();

    //Grass 3
    if (isNight_S) {
        glColor3ub(39, 74, 23);
    } else {
        glColor3ub(78, 148, 45);
    }
    glBegin(GL_TRIANGLES);
    glVertex2i(370, 190);
    glVertex2i(410, 190);
    glVertex2i(390, 220);
    glEnd();

    //Body
    if (isNight_S) {
        glColor3ub(50, 18, 6);
    } else {
        glColor3ub(132, 36, 12);
    }
    glBegin(GL_QUADS);
    glVertex2i(710, 120);
    glVertex2i(720, 120);
    glVertex2i(720, 150);
    glVertex2i(710, 150);
    glEnd();

    //Grass 1
    if (isNight_S) {
        glColor3ub(28, 68, 22);
    } else {
        glColor3ub(78, 148, 45);
    }
    glBegin(GL_TRIANGLES);
    glVertex2i(690, 135);
    glVertex2i(740, 140);
    glVertex2i(710, 185);
    glEnd();

    //Grass 2
    if (isNight_S) {
        glColor3ub(14, 59, 17);
    } else {
        glColor3ub(39, 118, 37);
    }
    glBegin(GL_TRIANGLES);
    glVertex2i(690, 160);
    glVertex2i(740, 160);
    glVertex2i(710, 210);
    glEnd();

    //Grass 3
    if (isNight_S) {
        glColor3ub(39, 74, 23);
    } else {
        glColor3ub(78, 148, 45);
    }
    glBegin(GL_TRIANGLES);
    glVertex2i(690, 190);
    glVertex2i(740, 190);
    glVertex2i(710, 220);
    glEnd();

    //Body
    if (isNight_S) {
        glColor3ub(50, 18, 6);
    } else {
        glColor3ub(132, 36, 12);
    }
    glBegin(GL_QUADS);
    glVertex2i(1180, 120);
    glVertex2i(1190, 120);
    glVertex2i(1190, 150);
    glVertex2i(1180, 150);
    glEnd();

    //Grass 1
    if (isNight_S) {
        glColor3ub(28, 68, 22);
    } else {
        glColor3ub(78, 148, 45);
    }
    glBegin(GL_TRIANGLES);
    glVertex2i(1160, 135);
    glVertex2i(1200, 140);
    glVertex2i(1180, 185);
    glEnd();

    //Grass 2
    if (isNight_S) {
        glColor3ub(14, 59, 17);
    } else {
        glColor3ub(39, 118, 37);
    }
    glBegin(GL_TRIANGLES);
    glVertex2i(1160, 160);
    glVertex2i(1200, 160);
    glVertex2i(1180, 210);
    glEnd();

    //Grass 3
    if (isNight_S) {
        glColor3ub(39, 74, 23);
    } else {
        glColor3ub(78, 148, 45);
    }
    glBegin(GL_TRIANGLES);
    glVertex2i(1160, 190);
    glVertex2i(1200, 190);
    glVertex2i(1180, 220);
    glEnd();
}

void BG() //DayBackground
{
    if (isNight_S) {
        glColor3ub(40, 60, 20);
    } else {
        glColor3ub(168, 189, 61);
    }
    glBegin(GL_QUADS);
    glVertex2i(0, 115);
    glVertex2i(1200, 115);
    glVertex2i(1200, 300);
    glVertex2i(0, 300);
    glEnd();
}

void Road_S() //Roads
{
    if (isNight_S) {
        glColor3ub(50, 50, 50);
    } else {
        glColor3ub(169, 169, 169);
    }
    glBegin(GL_QUADS);
    glVertex2i(0, 0);
    glVertex2i(0, 115);
    glVertex2i(1200, 115);
    glVertex2i(1200, 0);
    glEnd();

    int dashWidth = 20; // dash measurement
    int dashHeight = 5;
    int Road_SWidth = 1200;
    int Road_SCenterY = 60;

    if (isNight_S) {
        glColor3ub(180, 180, 180);
    } else {
        glColor3ub(255, 255, 255);
    }
    for (int i = 0; i < 25; i++)
    {
        int dashX = (Road_SWidth / 25) * i;
        glBegin(GL_QUADS);
        glVertex2i(dashX, Road_SCenterY);
        glVertex2i(dashX + dashWidth, Road_SCenterY);
        glVertex2i(dashX + dashWidth, Road_SCenterY + dashHeight);
        glVertex2i(dashX, Road_SCenterY + dashHeight);
        glEnd();
    }
}

void update_S(int value) {
    if (isMoving)
    {
        bus1X += busSpeed;
        bus2X += busSpeed;
        wheelAngle -= 10; // Rotate wheels in forward direction
    }
    if (bus1X > 1800) {
        bus1X = -350;
        bus2X = -1400;
    }
    glutPostRedisplay();
    glutTimerFunc(16, update_S, 0);
}

// Function to draw rotating wheels
void drawWheel_S(int cx, int cy) {
    glPushMatrix();
    glTranslatef(cx, cy, 0);
    glRotatef(wheelAngle, 0, 0, 1); // Rotate around center

    // Outer Black Wheel
    glColor3ub(0, 0, 0);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2i(0, 0);
    for (int j = 0; j <= 360; j += 10) {
        float angle = j * 3.14159 / 180;
        glVertex2i(cos(angle) * 20, sin(angle) * 20);
    }
    glEnd();

    // Inner White Circle
    glColor3ub(255, 255, 255);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2i(0, 0);
    for (int j = 0; j <= 360; j += 10) {
        float angle = j * 3.14159 / 180;
        glVertex2i(cos(angle) * 8, sin(angle) * 8);
    }
    glEnd();

    glPopMatrix();
}

void Bus1()//BlueBus
{
    glPushMatrix();
    glTranslatef(bus1X, 0, 0);

    //Bus Body
    if (isNight_S) {
        glColor3ub(100, 30, 30);
    } else {
        glColor3ub(255, 82, 75);
    }
    glBegin(GL_QUADS);
    glVertex2i(10, 30);
    glVertex2i(300, 30);
    glVertex2i(300, 110);
    glVertex2i(10, 110);
    glEnd();

    //Bus Shade
    glColor3ub(0, 0, 0);
    glBegin(GL_QUADS);
    glVertex2i(10, 70);
    glVertex2i(300, 70);
    glVertex2i(300, 110);
    glVertex2i(10, 110);
    glEnd();

    //Bus Window 1
    if (isNight_S) {
        glColor3ub(60, 90, 105);
    } else {
        glColor3ub(228, 255, 255);
    }
    glBegin(GL_QUADS);
    glVertex2i(15, 75);
    glVertex2i(50, 75);
    glVertex2i(50, 105);
    glVertex2i(15, 105);
    glEnd();

    //Bus Window 2
    if (isNight_S) {
        glColor3ub(60, 90, 105);
    } else {
        glColor3ub(228, 255, 255);
    }
    glBegin(GL_QUADS);
    glVertex2i(55, 75);
    glVertex2i(90, 75);
    glVertex2i(90, 105);
    glVertex2i(55, 105);
    glEnd();

    //Bus Window 3
    if (isNight_S) {
        glColor3ub(60, 90, 105);
    } else {
        glColor3ub(228, 255, 255);
    }
    glBegin(GL_QUADS);
    glVertex2i(95, 75);
    glVertex2i(130, 75);
    glVertex2i(130, 105);
    glVertex2i(95, 105);
    glEnd();

    //Bus Window 4
    if (isNight_S) {
        glColor3ub(60, 90, 105);
    } else {
        glColor3ub(228, 255, 255);
    }
    glBegin(GL_QUADS);
    glVertex2i(135, 75);
    glVertex2i(170, 75);
    glVertex2i(170, 105);
    glVertex2i(135, 105);
    glEnd();

    //Bus Door
    if (isNight_S) {
        glColor3ub(60, 90, 105);
    } else {
        glColor3ub(228, 255, 255);
    }
    glBegin(GL_QUADS);
    glVertex2i(175, 30);
    glVertex2i(210, 30);
    glVertex2i(210, 95);
    glVertex2i(175, 95);
    glEnd();

    //Bus Window 5
    if (isNight_S) {
        glColor3ub(60, 90, 105);
    } else {
        glColor3ub(228, 255, 255);
    }
    glBegin(GL_QUADS);
    glVertex2i(215, 75);
    glVertex2i(250, 75);
    glVertex2i(250, 105);
    glVertex2i(215, 105);
    glEnd();

    //Bus Window 6
    if (isNight_S) {
        glColor3ub(60, 90, 105);
    } else {
        glColor3ub(228, 255, 255);
    }
    glBegin(GL_QUADS);
    glVertex2i(255, 75);
    glVertex2i(290, 75);
    glVertex2i(290, 105);
    glVertex2i(255, 105);
    glEnd();

    //Bus Front Glass
    if (isNight_S) {
        glColor3ub(100, 30, 30);
    } else {
        glColor3ub(255, 82, 75);
    }
    glBegin(GL_QUADS);
    glVertex2i(300, 90);
    glVertex2i(315, 90);
    glVertex2i(315, 95);
    glVertex2i(300, 95);
    glEnd();

    //Bus Front Glass 2
    glColor3ub(0, 0, 0);
    glBegin(GL_QUADS);
    glVertex2i(308, 80);
    glVertex2i(315, 80);
    glVertex2i(315, 90);
    glVertex2i(308, 90);
    glEnd();

    // Wheels
    drawWheel_S(50, 20);
    drawWheel_S(250, 20);

    glPopMatrix();
}

void Bus2()
{
    glPushMatrix();
    glTranslatef(bus2X, 0, 0);

    //Bus Body
    if (isNight_S) {
        glColor3ub(25, 35, 112);
    } else {
        glColor3ub(44, 55, 145);
    }
    glBegin(GL_QUADS);
    glVertex2i(500, 30);
    glVertex2i(800, 30);
    glVertex2i(800, 110);
    glVertex2i(500, 110);
    glEnd();

    //Bus Shade
    glColor3ub(0, 0, 0);
    glBegin(GL_QUADS);
    glVertex2i(505, 70);
    glVertex2i(795, 70);
    glVertex2i(795, 105);
    glVertex2i(505, 105);
    glEnd();

    //Bus Window 1
    if (isNight_S) {
        glColor3ub(60, 90, 105);
    } else {
        glColor3ub(228, 255, 255);
    }
    glBegin(GL_QUADS);
    glVertex2i(510, 75);
    glVertex2i(545, 75);
    glVertex2i(545, 100);
    glVertex2i(510, 100);
    glEnd();

    //Bus Window 2
    if (isNight_S) {
        glColor3ub(60, 90, 105);
    } else {
        glColor3ub(228, 255, 255);
    }
    glBegin(GL_QUADS);
    glVertex2i(550, 75);
    glVertex2i(585, 75);
    glVertex2i(585, 100);
    glVertex2i(550, 100);
    glEnd();

    //Bus Window 3
    if (isNight_S) {
        glColor3ub(60, 90, 105);
    } else {
        glColor3ub(228, 255, 255);
    }
    glBegin(GL_QUADS);
    glVertex2i(590, 75);
    glVertex2i(625, 75);
    glVertex2i(625, 100);
    glVertex2i(590, 100);
    glEnd();

    //Bus Window 4
    if (isNight_S) {
        glColor3ub(60, 90, 105);
    } else {
        glColor3ub(228, 255, 255);
    }
    glBegin(GL_QUADS);
    glVertex2i(630, 75);
    glVertex2i(665, 75);
    glVertex2i(665, 100);
    glVertex2i(630, 100);
    glEnd();

    //Bus Door
    if (isNight_S) {
        glColor3ub(60, 90, 105);
    } else {
        glColor3ub(228, 255, 255);
    }
    glBegin(GL_QUADS);
    glVertex2i(670, 30);
    glVertex2i(705, 30);
    glVertex2i(705, 95);
    glVertex2i(670, 95);
    glEnd();

    //Bus Window 5
    if (isNight_S) {
        glColor3ub(60, 90, 105);
    } else {
        glColor3ub(228, 255, 255);
    }
    glBegin(GL_QUADS);
    glVertex2i(710, 75);
    glVertex2i(745, 75);
    glVertex2i(745, 100);
    glVertex2i(710, 100);
    glEnd();

    //Bus Window 6
    if (isNight_S) {
        glColor3ub(60, 90, 105);
    } else {
        glColor3ub(228, 255, 255);
    }
    glBegin(GL_QUADS);
    glVertex2i(750, 75);
    glVertex2i(785, 75);
    glVertex2i(785, 100);
    glVertex2i(750, 100);
    glEnd();

    //Bus Front Glass
    if (isNight_S) {
        glColor3ub(25, 35, 112);
    } else {
        glColor3ub(44, 55, 145);
    }
    glBegin(GL_QUADS);
    glVertex2i(800, 90);
    glVertex2i(815, 90);
    glVertex2i(815, 95);
    glVertex2i(800, 95);
    glEnd();

    //Bus Front Glass 2
    glColor3ub(0, 0, 0);
    glBegin(GL_QUADS);
    glVertex2i(808, 80);
    glVertex2i(815, 80);
    glVertex2i(815, 90);
    glVertex2i(808, 90);
    glEnd();

    //Wheel
    drawWheel_S(540, 20);
    drawWheel_S(740, 20);

    glPopMatrix();
}

void Plane_S()//Airplane
{
    glPushMatrix();
    glTranslatef(Plane_SX, 0, 0);

    // Plane_S Body
    if (isNight_S) {
        glColor3ub(20, 50, 80);
    } else {
        glColor3ub(0, 102, 2);
    }
    glBegin(GL_QUADS);
    glVertex2i(325, 500);
    glVertex2i(500, 500);
    glVertex2i(465, 520);
    glVertex2i(360, 520);
    glEnd();

    // Plane_S Back Wind
    if (isNight_S) {
        glColor3ub(150, 20, 20);
    } else {
        glColor3ub(249, 4, 0);
    }
    glBegin(GL_TRIANGLES);
    glVertex2i(465, 520);
    glVertex2i(500, 500);
    glVertex2i(530, 530);
    glEnd();

    // Plane_S Down Wind
    if (isNight_S) {
        glColor3ub(150, 20, 20);
    } else {
        glColor3ub(249, 4, 0);
    }
    glBegin(GL_QUADS);
    glVertex2i(400, 480);
    glVertex2i(420, 475);
    glVertex2i(420, 500);
    glVertex2i(390, 500);
    glEnd();

    // Plane_S Up Wind
    if (isNight_S) {
        glColor3ub(150, 20, 20);
    } else {
        glColor3ub(249, 4, 0);
    }
    glBegin(GL_QUADS);
    glVertex2i(390, 520);
    glVertex2i(420, 520);
    glVertex2i(420, 545);
    glVertex2i(400, 540);
    glEnd();

    // Plane_S Glass 1
    if (isNight_S) {
        glColor3ub(180, 200, 255);
    } else {
        glColor3ub(0, 0, 254);
    }
    glBegin(GL_QUADS);
    glVertex2i(360, 507);
    glVertex2i(377, 507);
    glVertex2i(377, 512);
    glVertex2i(360, 512);
    glEnd();

    // Plane_S Glass 2
    if (isNight_S) {
        glColor3ub(180, 200, 255);
    } else {
        glColor3ub(0, 0, 254);
    }
    glBegin(GL_QUADS);
    glVertex2i(395, 507);
    glVertex2i(412, 507);
    glVertex2i(412, 512);
    glVertex2i(395, 512);
    glEnd();

    // Plane_S Glass 3
    if (isNight_S) {
        glColor3ub(180, 200, 255);
    } else {
        glColor3ub(0, 0, 254);
    }
    glBegin(GL_QUADS);
    glVertex2i(430, 507);
    glVertex2i(447, 507);
    glVertex2i(447, 512);
    glVertex2i(430, 512);
    glEnd();

    glPopMatrix();
}

// Function to update Plane_S position
void updatePlane_S(int value)
{
    Plane_SX -= 5.0f;
    if (Plane_SX < -1200)
        Plane_SX = 1200.0f;
    glutPostRedisplay();
    glutTimerFunc(20, updatePlane_S, 0);
}

/*-----------Rain_S Code------------*/
void Rain_S(int value) //Rain
{
    if (Rain_Sday_S)
    {
        glColor3ub(197, 226, 247);
        glBegin(GL_LINES);
        for (int i = 0; i < 1000; i++)
        {
            int x = rand() % 1200;
            int y = rand() % 600;
            glVertex2d(x, y);
            glVertex2d(x, y - 10);
        }
        glEnd();
    }
}

/*-------------Display text on screen---------------*/
void drawText_S(const char* text, float x, float y) {
    if (isNight_S) glColor3ub(255, 255, 255);
    else glColor3ub(0, 0, 0);
    glRasterPos2f(x, y);
    while (*text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *text);
        text++;
    }
}

void drawText_S1 (const char* text, float x, float y) {
    if (isNight_S) glColor3ub(255, 255, 255);
    else glColor3ub(0, 0, 0);
    glRasterPos2f(x, y);
    while (*text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *text);
        text++;
    }
}

void drawSecnery1() //Stationary
{
    glClear(GL_COLOR_BUFFER_BIT);
    DaySky_S();
    BG();
    Sun_S();
    DayBuilding1_S();
    DayBuilding2_S();
    DayBuilding3_S();
    DayBuilding4_S();
    StationaryShop();
    Shade();
    School();
    College();
    Tree_S();
    Road_S();
    drawText_S("Stationary Shop", 140, 350);//StationaryShop
    drawText_S1("School", 520, 230);//School   
    drawText_S1("College", 915, 280);//College
    Bus1();
    Bus2();
    Plane_S();
    cloudSObj_S.DaycloudS();
    Rain_S(0);
    glFlush();
    glutSwapBuffers();
}

void myInit(void) {
    glClearColor(255, 255, 255, 0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 1200.0, 0.0, 600.0);
}

void displayControls() {
    cout << "=====================================" << endl;
    cout << "   Modern Arena   " << endl;
    cout << "=====================================" << endl;
    cout << "Keyboard Controls:" << endl;
    cout << " R - Start Rain" << endl;
    cout << " T - Stop Rain" << endl;
    cout << " G - Start Bus/Car Movement" << endl;
    cout << " O - Stop Bus/Car Movement" << endl;
    cout << " N - Night Mode" << endl;
    cout << " D - Day Mode" << endl;
    cout << " ESC - Exit" << endl;
    cout << "=====================================" << endl;
}

void keyboardHandler(unsigned char key, int x, int y) {
    switch (key) {
        case 'r': case 'R':
            Rain_Sday_S = true;
            glutPostRedisplay();
            break;
        case 't': case 'T':
            Rain_Sday_S = false;
            glutPostRedisplay();
            break;
        case 'o': case 'O':
            isMoving = false;
            break;
        case 'g': case 'G':
            isMoving = true;
            break;
        case 'n': case 'N':
            isNight_S = true;
            glutPostRedisplay();
            break;
        case 'd': case 'D':
            isNight_S = false;
            glutPostRedisplay();
            break;
        case 27: // ESC key
            exit(0);
            break;
    }
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1200, 600);
    glutInitWindowPosition(100, 150);
    glutCreateWindow("Modern Arena");

    myInit();
    displayControls();

    glutDisplayFunc(drawSecnery1);
    glutKeyboardFunc(keyboardHandler);
    glutTimerFunc(16, update_S, 0);
    glutTimerFunc(20, updatePlane_S, 0);
    glutTimerFunc(0, timer_S, 0);

    glutMainLoop();
    return 0;
}

