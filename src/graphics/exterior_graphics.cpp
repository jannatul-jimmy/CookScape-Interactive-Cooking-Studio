#include <graphics.h>
#include "graphics_common.h"
#include "exterior_graphics.h"

#define EC_SKIN    COLOR(238, 190, 156)
#define EC_WHITE   COLOR(246, 244, 238)
#define EC_HAIR_F  COLOR(146, 84, 60)
#define EC_HAIR_M  COLOR(130, 76, 52)
#define EC_SHIRT_F COLOR(208, 108, 130)
#define EC_SHIRT_M COLOR(70, 124, 190)
#define EC_JEANS   COLOR(98, 140, 190)
#define EC_NAVY    COLOR(44, 56, 84)

static float g_ecK  = 1.0f;   // scale of one interior unit
static float g_ecX0 = 0.0f;   // screen position of the body centre
static float g_ecY0 = 0.0f;   // screen position of the head centre
static int   g_ecStep = 0;    // walking animation counter

static int ecPX(float u) { return (int)(g_ecX0 + u * g_ecK + 0.5f); }
static int ecPY(float v) { return (int)(g_ecY0 + v * g_ecK + 0.5f); }
static int ecTH(float w)
{
    int t = (int)(w * g_ecK + 0.5f);
    return t < 1 ? 1 : t;
}

static void ecOval(float u, float v, float rx, float ry, int fill, int edge = -1)
{
    int rxs = (int)(rx * g_ecK + 0.5f);
    int rys = (int)(ry * g_ecK + 0.5f);
    if (rxs < 1) rxs = 1;
    if (rys < 1) rys = 1;

    setfillstyle(SOLID_FILL, fill);
    setcolor(edge < 0 ? fill : edge);
    fillellipse(ecPX(u), ecPY(v), rxs, rys);
}

static void ecRect(float u1, float v1, float u2, float v2, int color)
{
    setfillstyle(SOLID_FILL, color);
    setcolor(color);
    bar(ecPX(u1), ecPY(v1), ecPX(u2), ecPY(v2));
}

static void ecSeg(float u1, float v1, float u2, float v2, int color, float w)
{
    setcolor(color);
    setlinestyle(SOLID_LINE, 0, ecTH(w));
    line(ecPX(u1), ecPY(v1), ecPX(u2), ecPY(v2));
    setlinestyle(SOLID_LINE, 0, 1);
}

void drawCustomer(int x, int y, bool female)
{
    // the customers walk to the right
    float d = 1.0f;

    // ~160 interior units are as tall as the old 118-unit figure was
    g_ecK  = 0.85f * (float)screenH / 700.0f;
    g_ecX0 = (float)X(x);
    g_ecY0 = (float)Y(y);

    float sw = ((g_ecStep / 3) % 2 == 0) ? 6.0f : -6.0f;

    int shirt = female ? EC_SHIRT_F : EC_SHIRT_M;
    int pants = female ? EC_JEANS   : EC_NAVY;
    int hair  = female ? EC_HAIR_F  : EC_HAIR_M;

    // long hair behind the body
    if (female)
        ecOval(-d * 8, 16, 16, 30, hair);

    // legs and shoes
    ecSeg(-5, 76, -6 + sw, 148, pants, 8);
    ecSeg( 5, 76,  6 - sw, 148, pants, 8);
    ecOval(-2 + sw + d * 4, 151, 9, 3.5f, EC_WHITE, COLOR(170, 170, 170));
    ecOval( 2 - sw + d * 4, 151, 9, 3.5f, EC_WHITE, COLOR(170, 170, 170));

    // body
    ecRect(-15, 17, 15, 80, shirt);
    ecOval(0, 19, 15, 6, shirt);

    // arms
    ecSeg(-13, 26, -15 - sw, 62, shirt, 7);
    ecSeg( 13, 26,  15 + sw, 62, shirt, 7);
    ecOval(-15 - sw, 64, 3.5f, 3.5f, EC_SKIN);
    ecOval( 15 + sw, 64, 3.5f, 3.5f, EC_SKIN);

    // neck + head
    ecRect(-4, 12, 4, 20, EC_SKIN);
    ecOval(0, 0, 13, 16, EC_SKIN);

    // hair
    ecOval(0, -9, 14, 9, hair);
    ecOval(-d * 10, -1, 5, 10, hair);

    if (female)
        ecOval(-d * 9, 12, 6, 20, hair);

    // eye and mouth
    ecOval(d * 6, 1, 1.6f, 2, COLOR(40, 30, 30));
    ecSeg(d * 4, 8, d * 9, 8, COLOR(170, 90, 80), 1);
}

// ---------------- RESTAURANT EXTERIOR ----------------

void drawRestaurantExterior(int maleX, int femaleX, bool doorOpen)
{
    // Sky
    setfillstyle(SOLID_FILL, COLOR(35, 29, 38));
    bar(0, 0, screenW, screenH);

    // Ground
    setfillstyle(SOLID_FILL, COLOR(65, 55, 48));
    bar(0, Y(570), screenW, screenH);

    // Main building
    setfillstyle(SOLID_FILL, COLOR(105, 65, 45));
    bar(X(150), Y(130), X(850), Y(570));

    setcolor(COLOR(220, 165, 100));
    setlinestyle(SOLID_LINE, 0, 5);
    rectangle(X(150), Y(130), X(850), Y(570));

    // Roof
    setfillstyle(SOLID_FILL, COLOR(65, 40, 35));
    bar(X(125), Y(105), X(875), Y(145));

    // Restaurant signboard
    setfillstyle(SOLID_FILL, COLOR(45, 30, 25));
    bar(X(320), Y(155), X(680), Y(220));

    setcolor(COLOR(240, 185, 90));
    rectangle(X(320), Y(155), X(680), Y(220));

    drawText(500, 188, "CookScape", 4,
             COLOR(255, 195, 90));

    // Windows
    setfillstyle(SOLID_FILL, COLOR(55, 95, 110));
    bar(X(185), Y(250), X(350), Y(470));
    bar(X(650), Y(250), X(815), Y(470));

    setcolor(COLOR(220, 190, 140));
    rectangle(X(185), Y(250), X(350), Y(470));
    rectangle(X(650), Y(250), X(815), Y(470));

    line(X(267), Y(250), X(267), Y(470));
    line(X(732), Y(250), X(732), Y(470));

    // Entrance frame
    setfillstyle(SOLID_FILL, COLOR(45, 30, 25));
    bar(X(420), Y(250), X(580), Y(570));

    // ---------------- FULL GLASS SLIDING DOOR ----------------

    static int opening = 0;

    if (doorOpen)
    {
        if (opening < 70)
            opening += 5;
    }
    else
    {
        opening = 0;
    }

    // Warm restaurant interior behind the glass
    setfillstyle(SOLID_FILL, COLOR(155, 105, 65));
    bar(X(425), Y(255), X(575), Y(565));

    // Interior floor visible through glass
    setfillstyle(SOLID_FILL, COLOR(100, 70, 50));
    bar(X(425), Y(500), X(575), Y(565));

    // Glass panel dimensions
    int leftStart = 425 - opening;
    int leftEnd = 500 - opening;

    int rightStart = 500 + opening;
    int rightEnd = 575 + opening;

    // LEFT GLASS PANEL
    setfillstyle(SOLID_FILL, COLOR(105, 155, 165));
    bar(X(leftStart), Y(255), X(leftEnd), Y(565));

    setcolor(COLOR(190, 225, 225));
    line(X(leftStart + 12), Y(275),
         X(leftStart + 12), Y(535));

    line(X(leftStart + 25), Y(275),
         X(leftStart + 25), Y(535));

    setcolor(COLOR(225, 185, 115));
    setlinestyle(SOLID_LINE, 0, 4);

    rectangle(X(leftStart), Y(255),
              X(leftEnd), Y(565));

    // RIGHT GLASS PANEL
    setfillstyle(SOLID_FILL, COLOR(105, 155, 165));
    bar(X(rightStart), Y(255), X(rightEnd), Y(565));

    setcolor(COLOR(190, 225, 225));
    line(X(rightEnd - 25), Y(275),
         X(rightEnd - 25), Y(535));

    line(X(rightEnd - 12), Y(275),
         X(rightEnd - 12), Y(535));

    setcolor(COLOR(225, 185, 115));

    rectangle(X(rightStart), Y(255),
              X(rightEnd), Y(565));

    // Door handles
    if (opening < 70)
    {
        setfillstyle(SOLID_FILL, COLOR(245, 195, 95));

        bar(X(leftEnd - 8), Y(390),
            X(leftEnd - 3), Y(435));

        bar(X(rightStart + 3), Y(390),
            X(rightStart + 8), Y(435));
    }

    // Decorative lights
    setfillstyle(SOLID_FILL, COLOR(255, 205, 105));

    fillellipse(X(390), Y(235), RX(12), RY(12));
    fillellipse(X(610), Y(235), RX(12), RY(12));

    // Customers
    if (maleX >= 0)
        drawCustomer(maleX, 455, false);

    if (femaleX >= 0)
        drawCustomer(femaleX, 455, true);
}

// ---------------- FLICKER-FREE SCREEN UPDATE ----------------

void renderExteriorFrame(int maleX, int femaleX, bool doorOpen)
{
    static int page = 0;

    setactivepage(page);

    g_ecStep++;                       // legs / arms swing while walking

    drawRestaurantExterior(maleX, femaleX, doorOpen);

    setvisualpage(page);

    page = 1 - page;
}

// ---------------- CUSTOMER ENTRY ANIMATION ----------------

void runExteriorScene()
{
    int maleX = 100;
    int femaleX = 20;

    // Customers approach the restaurant
    for (int i = 0; i <= 1; i++)
    {
        maleX = 100 + i * 100;
        femaleX = 20 + i * 100;

        renderExteriorFrame(maleX, femaleX, false);
        delay(250);
    }

    // Both customers approach the entrance
    for (int x = 200; x <= 420; x += 5)
    {
        maleX = x;
        femaleX = x - 65;

        renderExteriorFrame(maleX, femaleX, false);
        delay(25);
    }

    // Door opens
    renderExteriorFrame(maleX, femaleX, true);
    delay(300);

    // Male enters
    for (int x = maleX; x <= 500; x += 5)
    {
        renderExteriorFrame(x, femaleX, true);
        delay(25);
    }

    // Male disappears inside the restaurant
    renderExteriorFrame(-100, femaleX, true);
    delay(200);

    // Female enters
    for (int x = femaleX; x <= 500; x += 5)
    {
        renderExteriorFrame(-100, x, true);
        delay(25);
    }

    // Female disappears inside the restaurant
    renderExteriorFrame(-100, -100, true);
    delay(300);

    // Door closes automatically
    renderExteriorFrame(-100, -100, false);

    delay(700);
}