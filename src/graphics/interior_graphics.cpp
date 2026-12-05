// =====================================================================
//  interior_graphics.cpp
//  CookScape - restaurant INTERIOR scene (matches the reference picture)
//
//  HOW IT WORKS
//  Everything here is drawn in the coordinates of the reference picture
//  (957 x 537).  U()/V() convert those to real screen pixels, so the scene
//  keeps the picture's proportions on any 16:9 screen.
//
//  Public functions (same as interior_graphics.h):
//      void drawRestaurantInterior();   // draws the full still picture
//      void runRestaurantInterior();    // animation: customers, waiter, tablet
// =====================================================================
#include <graphics.h>
#include <conio.h>
#include <cmath>
#include <cstring>

#include "graphics_common.h"
#include "interior_graphics.h"
#include "../modules/menu_order.h"
#include "../modules/order_board.h"
#include "../modules/kitchen.h"
#include "../modules/serving.h"
#include "../modules/billing.h"

// =====================================================================
// 1. SCALING  (reference picture pixels -> screen pixels)
// =====================================================================

#define REF_W 957.0f
#define REF_H 537.0f

static int U(float u)  { return (int)(u * screenW / REF_W + 0.5f); }
static int V(float v)  { return (int)(v * screenH / REF_H + 0.5f); }

static int SX(float r)
{
    int s = (int)(r * screenW / REF_W + 0.5f);
    return s < 1 ? 1 : s;
}

static int SY(float r)
{
    int s = (int)(r * screenH / REF_H + 0.5f);
    return s < 1 ? 1 : s;
}

static int TH(float w)
{
    int t = (int)(w * screenW / REF_W + 0.5f);
    return t < 1 ? 1 : t;
}

// =====================================================================
// 2. COLOURS (taken from the reference picture)
// =====================================================================

#define K_FRAME      COLOR(24, 20, 22)
#define K_MORTAR     COLOR(236, 176, 138)
#define K_BRICK_A    COLOR(221, 120, 77)
#define K_BRICK_B    COLOR(207, 106, 68)
#define K_BRICK_C    COLOR(229, 134, 90)
#define K_BASE       COLOR(128, 66, 46)
#define K_BASE_HI    COLOR(150, 84, 58)
#define K_FLOOR      COLOR(205, 126, 90)
#define K_FLOOR_LINE COLOR(216, 144, 106)
#define K_SHADOW     COLOR(184, 108, 76)

#define K_WIN_FRAME  COLOR(110, 54, 34)
#define K_WIN_GLASS  COLOR(247, 229, 190)
#define K_WIN_HI     COLOR(253, 242, 212)

#define K_CORD       COLOR(60, 40, 32)
#define K_SOCKET     COLOR(70, 48, 36)
#define K_HALO       COLOR(240, 168, 108)
#define K_BULB       COLOR(255, 226, 140)

#define K_LEAF_A     COLOR(76, 140, 70)
#define K_LEAF_B     COLOR(54, 110, 54)
#define K_POT        COLOR(163, 74, 50)
#define K_POT_D      COLOR(118, 52, 36)

#define K_TABLE_TOP  COLOR(247, 234, 204)
#define K_TABLE_EDGE COLOR(206, 178, 146)
#define K_WOOD       COLOR(128, 64, 42)
#define K_WOOD_D     COLOR(94, 46, 32)

#define K_PINK       COLOR(226, 88, 120)
#define K_PINK_D     COLOR(204, 66, 102)
#define K_PINK_HI    COLOR(246, 140, 164)

#define K_SKIN       COLOR(238, 190, 156)
#define K_BLACK      COLOR(32, 30, 34)
#define K_WHITE      COLOR(246, 244, 238)
#define K_RED        COLOR(178, 38, 52)

// =====================================================================
// 3. SMALL DRAWING TOOLS
// =====================================================================

static void rectFill(float x1, float y1, float x2, float y2, int color)
{
    if (x1 > x2) { float t = x1; x1 = x2; x2 = t; }
    if (y1 > y2) { float t = y1; y1 = y2; y2 = t; }

    setfillstyle(SOLID_FILL, color);
    bar(U(x1), V(y1), U(x2), V(y2));
}

static void rectLine(float x1, float y1, float x2, float y2, int color)
{
    setcolor(color);
    rectangle(U(x1), V(y1), U(x2), V(y2));
}

static void ovalFill(float x, float y, float rx, float ry,
                     int fill, int edge = -1)
{
    setfillstyle(SOLID_FILL, fill);
    setcolor(edge < 0 ? fill : edge);
    fillellipse(U(x), V(y), SX(rx), SY(ry));
}

static void seg(float x1, float y1, float x2, float y2,
                int color, float w = 1.0f)
{
    setcolor(color);
    setlinestyle(SOLID_LINE, 0, TH(w));
    line(U(x1), V(y1), U(x2), V(y2));
    setlinestyle(SOLID_LINE, 0, NORM_WIDTH);
}

// p = x0,y0,x1,y1,...  (n points)
static void polyFill(const float* p, int n, int fill, int edge = -1)
{
    int pts[48];

    if (n > 24) n = 24;

    for (int i = 0; i < n; i++)
    {
        pts[2 * i]     = U(p[2 * i]);
        pts[2 * i + 1] = V(p[2 * i + 1]);
    }

    setfillstyle(SOLID_FILL, fill);
    setcolor(edge < 0 ? fill : edge);
    fillpoly(n, pts);
}

// a pointed leaf from (bx,by) to (tx,ty)
static void leaf(float bx, float by, float tx, float ty, float w, int color)
{
    float dx = tx - bx, dy = ty - by;
    float len = sqrt(dx * dx + dy * dy);

    if (len < 0.01f) return;

    float px = -dy / len * w, py = dx / len * w;
    float mx = bx + dx * 0.5f, my = by + dy * 0.5f;

    float p[8] = { bx, by, mx + px, my + py, tx, ty, mx - px, my - py };
    polyFill(p, 4, color);
}

// =====================================================================
// 4. WALL, FLOOR, WINDOWS, LIGHTS, PLANTS
// =====================================================================

#define SCENE_L   12.0f
#define SCENE_T    8.0f
#define SCENE_R  943.0f
#define SCENE_B  525.0f
#define WALL_R   713.0f      // right end of the brick wall (kitchen starts)
#define WALL_B   210.0f      // bottom of the bricks

static void drawBrickWall()
{
    rectFill(SCENE_L, SCENE_T, WALL_R, WALL_B, K_MORTAR);

    const float bh = 20.5f;
    const float bw = 54.0f;

    int row = 0;

    for (float y = SCENE_T; y < WALL_B; y += bh, row++)
    {
        float offset = (row % 2) ? bw / 2 : 0;
        int col = 0;

        for (float x = SCENE_L - offset; x < WALL_R; x += bw, col++)
        {
            float x1 = x + 1.5f, x2 = x + bw - 1.5f;
            float y1 = y + 1.5f, y2 = y + bh - 1.5f;

            if (x1 < SCENE_L) x1 = SCENE_L;
            if (x2 > WALL_R)  x2 = WALL_R;
            if (y2 > WALL_B)  y2 = WALL_B;
            if (x2 <= x1 || y2 <= y1) continue;

            int pick = (row * 5 + col * 3) % 3;
            int color = (pick == 0) ? K_BRICK_A
                      : (pick == 1) ? K_BRICK_B : K_BRICK_C;

            rectFill(x1, y1, x2, y2, color);
        }
    }

    // dark wooden band under the bricks
    rectFill(SCENE_L, WALL_B - 2, WALL_R, 242, K_BASE);
    rectFill(SCENE_L, WALL_B - 2, WALL_R, WALL_B + 2, K_BASE_HI);
}

static void drawFloor()
{
    rectFill(SCENE_L, 242, SCENE_R, SCENE_B, K_FLOOR);

    for (float x = SCENE_L; x < SCENE_R; x += 62)
        seg(x, 242, x, SCENE_B, K_FLOOR_LINE);

    for (float y = 312; y < SCENE_B; y += 70)
        seg(SCENE_L, y, SCENE_R, y, K_FLOOR_LINE);
}

static void drawPane(float px, float py, float pw, float ph)
{
    // two diagonal light streaks
    float a[8] = { px + pw * 0.55f, py, px + pw * 0.75f, py,
                   px + pw * 0.30f, py + ph, px + pw * 0.10f, py + ph };
    float b[8] = { px + pw * 0.82f, py, px + pw * 0.92f, py,
                   px + pw * 0.66f, py + ph, px + pw * 0.56f, py + ph };

    polyFill(a, 4, K_WIN_HI);
    polyFill(b, 4, K_WIN_HI);
}

static void drawWindow(float x0)
{
    const float y0 = 46;

    // wooden frame
    rectFill(x0, y0, x0 + 192, 190, K_WIN_FRAME);

    // glass
    rectFill(x0 + 8, y0 + 8, x0 + 184, 182, K_WIN_GLASS);

    // light streaks in the four panes
    drawPane(x0 + 8,  y0 + 8, 85, 61);
    drawPane(x0 + 99, y0 + 8, 85, 61);
    drawPane(x0 + 8,  121,    85, 61);
    drawPane(x0 + 99, 121,    85, 61);

    // cross bars
    rectFill(x0 + 93, y0 + 8, x0 + 99, 182, K_WIN_FRAME);
    rectFill(x0 + 8, 115, x0 + 184, 121, K_WIN_FRAME);

    // window sill
    rectFill(x0 - 5, 190, x0 + 197, 197, K_BASE);
}

static void drawBulb(float x, float y)
{
    seg(x, SCENE_T, x, y - 13, K_CORD, 1);
    rectFill(x - 3, y - 14, x + 3, y - 7, K_SOCKET);

    ovalFill(x, y, 15, 17, K_HALO);                              // glow
    ovalFill(x, y, 8, 10, K_BULB, COLOR(255, 240, 190));         // bulb
    ovalFill(x - 2, y - 3, 3, 4, COLOR(255, 250, 225));          // shine
}

static void drawLights()
{
    // left group
    drawBulb(27, 88);   drawBulb(50, 66);   drawBulb(70, 110);
    // middle group
    drawBulb(313, 88);  drawBulb(335, 66);  drawBulb(354, 108);
    // right group
    drawBulb(616, 88);  drawBulb(638, 108); drawBulb(659, 66);
}

static void drawPlant(float x, float baseY)
{
    float topY = baseY - 26;

    // leaves first, pot in front
    float tipX[7] = { -20,  20,   0, -26,  26,  -9,  10 };
    float tipY[7] = { -52, -56, -80, -26, -30, -66, -68 };

    for (int i = 0; i < 7; i++)
    {
        seg(x, topY, x + tipX[i], topY + tipY[i] * 0.55f, K_LEAF_B, 1);
        leaf(x, topY, x + tipX[i], topY + tipY[i],
             10, (i % 2) ? K_LEAF_A : K_LEAF_B);
    }

    float pot[8] = { x - 14, baseY - 24, x + 14, baseY - 24,
                     x + 11, baseY,      x - 11, baseY };
    polyFill(pot, 4, K_POT, K_POT_D);

    rectFill(x - 16, baseY - 28, x + 16, baseY - 23, COLOR(185, 88, 58));
}

// =====================================================================
// 5. KITCHEN (top right)
// =====================================================================

static void drawKitchen()
{
    // tiled wall
    rectFill(WALL_R, SCENE_T, SCENE_R, 213, COLOR(112, 96, 88));

    for (float x = WALL_R; x < SCENE_R; x += 29)
        seg(x, SCENE_T, x, 213, COLOR(92, 78, 72));

    for (float y = SCENE_T + 7; y < 213; y += 29)
        seg(WALL_R, y, SCENE_R, y, COLOR(92, 78, 72));

    // sign "LIVE KITCHEN"
    rectFill(755, 15, 878, 37, COLOR(28, 24, 24));

    int ts = (int)(screenW / REF_W + 0.5f);
    if (ts < 1) ts = 1;

    setbkcolor(COLOR(28, 24, 24));
    setcolor(COLOR(245, 245, 245));
    settextstyle(DEFAULT_FONT, HORIZ_DIR, ts);
    settextjustify(LEFT_TEXT, TOP_TEXT);
    outtextxy(U(764), V(26) - 4 * ts, (char*)"LIVE KITCHEN");
    setbkcolor(BLACK);

    // exhaust hood
    rectFill(800, 38, 838, 82, COLOR(130, 134, 134));
    float hood[8] = { 768, 82, 870, 82, 864, 96, 774, 96 };
    polyFill(hood, 4, COLOR(160, 163, 160), COLOR(120, 124, 122));

    // hanging utensils
    seg(852, 98, 852, 116, COLOR(210, 170, 60), 1);
    seg(862, 98, 862, 112, COLOR(210, 170, 60), 1);

    // shelf with two bowls
    rectFill(725, 120, 892, 125, COLOR(150, 90, 60));
    ovalFill(745, 115, 10, 5, K_WHITE, COLOR(200, 200, 195));
    ovalFill(771, 115, 10, 5, K_WHITE, COLOR(200, 200, 195));
}

static void drawChef()
{
    const float cx = 818;

    // arms (behind coat)
    seg(832, 164, 852, 196, K_WHITE, 7);
    seg(804, 166, 800, 202, K_WHITE, 7);
    ovalFill(855, 198, 4, 4, K_SKIN);
    ovalFill(800, 205, 4, 4, K_SKIN);

    // coat
    float coat[8] = { cx - 15, 155, cx + 15, 155, cx + 18, 215, cx - 18, 215 };
    polyFill(coat, 4, K_WHITE, COLOR(214, 210, 200));
    ovalFill(cx, 168, 1.5f, 1.5f, COLOR(150, 140, 125));
    ovalFill(cx, 183, 1.5f, 1.5f, COLOR(150, 140, 125));
    ovalFill(cx, 198, 1.5f, 1.5f, COLOR(150, 140, 125));

    // head
    ovalFill(cx, 142, 10, 12, K_SKIN);
    ovalFill(cx - 3, 144, 1.3f, 1.6f, K_BLACK);
    ovalFill(cx + 3, 144, 1.3f, 1.6f, K_BLACK);

    // hat
    ovalFill(cx - 9, 118, 9, 9, K_WHITE, COLOR(220, 216, 206));
    ovalFill(cx,     113, 10, 10, K_WHITE, COLOR(220, 216, 206));
    ovalFill(cx + 9, 118, 9, 9, K_WHITE, COLOR(220, 216, 206));
    rectFill(cx - 10, 120, cx + 10, 131, K_WHITE);
    rectLine(cx - 10, 120, cx + 10, 131, COLOR(220, 216, 206));
}

static void drawKitchenCounter()
{
    // cutting board with food
    rectFill(726, 204, 776, 213, COLOR(205, 165, 110));
    ovalFill(742, 204, 5, 2.5f, COLOR(200, 70, 60));
    ovalFill(756, 204, 5, 2.5f, COLOR(110, 170, 80));

    // stove top and burners
    rectFill(808, 203, 915, 213, COLOR(40, 44, 46));
    for (int i = 0; i < 3; i++)
    {
        float bx = 825 + i * 38;
        setcolor(COLOR(205, 125, 50));
        ellipse(U(bx), V(207), 0, 360, SX(11), SY(2));
    }

    // pot (cooking)
    rectFill(846, 189, 878, 203, COLOR(78, 82, 84));
    ovalFill(862, 189, 16, 4, COLOR(100, 104, 106), COLOR(60, 64, 66));
    seg(878, 193, 892, 193, COLOR(50, 52, 54), 3);

    // counter top + front
    rectFill(WALL_R, 213, SCENE_R, 222, COLOR(184, 186, 182));
    rectFill(WALL_R, 222, SCENE_R, 280, COLOR(150, 154, 150));
    rectLine(WALL_R, 222, SCENE_R, 280, COLOR(186, 188, 176));

    // cabinet panel
    rectFill(727, 236, 803, 262, COLOR(138, 142, 138));
    rectLine(727, 236, 803, 262, COLOR(96, 100, 98));
    rectFill(762, 246, 770, 250, COLOR(40, 40, 44));

}

// =====================================================================
// 6. TABLES AND CHAIRS
// =====================================================================

static void drawTableShadow(float cx, float cy, float pedestalH)
{
    ovalFill(cx, cy + pedestalH + 6, 100, 9, K_SHADOW);
}

static void drawTableLegs(float cx, float cy, float pedestalH)
{
    rectFill(cx - 6, cy + 8, cx + 6, cy + pedestalH, K_WOOD);
    ovalFill(cx, cy + pedestalH + 1, 30, 5, K_WOOD_D);
}

static void drawTableTop(float cx, float cy, bool vase)
{
    ovalFill(cx, cy + 4, 68, 12, K_TABLE_EDGE);
    ovalFill(cx, cy,     68, 12, K_TABLE_TOP, COLOR(255, 248, 228));

    if (vase)
    {
        seg(cx, cy - 8, cx, cy - 18, COLOR(70, 130, 64), 1);
        leaf(cx, cy - 14, cx - 7, cy - 21, 2, K_LEAF_A);
        leaf(cx, cy - 14, cx + 7, cy - 21, 2, K_LEAF_A);
        ovalFill(cx, cy - 3, 5, 7, COLOR(232, 100, 140), K_PINK_HI);
    }
}

// dir = +1 : seat goes to the right of the back (left-side chair)
// dir = -1 : seat goes to the left  of the back (right-side chair)
static void drawChair(float xBack, float seatY, float dir, float backH)
{
    // back rest
    float back[8] = { xBack, seatY - backH,
                      xBack + dir * 15, seatY - backH - 2,
                      xBack + dir * 17, seatY,
                      xBack + dir * 2,  seatY + 2 };
    polyFill(back, 4, K_PINK, K_PINK_HI);

    // seat
    float seat[8] = { xBack, seatY,
                      xBack + dir * 48, seatY + 3,
                      xBack + dir * 46, seatY + 13,
                      xBack, seatY + 11 };
    polyFill(seat, 4, K_PINK_D, K_PINK_HI);

    // legs
    seg(xBack + dir * 4,  seatY + 11, xBack - dir * 2,  seatY + 48, K_WOOD_D, 3);
    seg(xBack + dir * 42, seatY + 13, xBack + dir * 46, seatY + 50, K_WOOD_D, 3);
}

static void drawNormalTable(float cx, float cy, float seatY, float xL, float xR)
{
    drawTableShadow(cx, cy, 53);
    drawChair(xL, seatY, +1, 40);
    drawChair(xR, seatY, -1, 40);
    drawTableLegs(cx, cy, 53);
    drawTableTop(cx, cy, true);
}

// the table that the customers sit at = bottom-right table of the 2 x 2 group
#define T4_X 480.0f
#define T4_Y 375.0f
#define T4_CHAIR_L 371.0f    // back of the left chair  (seat goes to the right)
#define T4_CHAIR_R 589.0f    // back of the right chair (seat goes to the left)
#define T4_SEAT_Y  408.0f    // seat height of the two chairs (the legs of the customers rest on it)

static void drawTable4Front()          // legs + top, drawn AFTER the customers
{
    drawTableLegs(T4_X, T4_Y, 53);
    drawTableTop(T4_X, T4_Y, true);
}

// =====================================================================
// 7. STATIC SCENE + FRAME BORDER
// =====================================================================

static void drawRoundCorner(float cx, float cy, float sx, float sy, float r)
{
    // fills the area between the corner and a quarter circle
    float p[24];
    int n = 0;

    p[n++] = cx;
    p[n++] = cy;

    for (int i = 0; i <= 8; i++)
    {
        float a = 3.14159265f * 0.5f * i / 8.0f;

        // circle centre is (cx + sx*r, cy + sy*r)
        p[n++] = cx + sx * r - sx * r * sin(a);
        p[n++] = cy + sy * r - sy * r * cos(a);
    }

    polyFill(p, n / 2, K_FRAME);
}

static void drawFrameBorder()
{
    // hides anything that is outside the picture (walking people, etc.)
    rectFill(0, 0, REF_W, SCENE_T, K_FRAME);
    rectFill(0, SCENE_B, REF_W, REF_H, K_FRAME);
    rectFill(0, 0, SCENE_L, REF_H, K_FRAME);
    rectFill(SCENE_R, 0, REF_W, REF_H, K_FRAME);

    // rounded corners
    drawRoundCorner(SCENE_L, SCENE_T, +1, +1, 16);
    drawRoundCorner(SCENE_R, SCENE_T, -1, +1, 16);
    drawRoundCorner(SCENE_L, SCENE_B, +1, -1, 16);
    drawRoundCorner(SCENE_R, SCENE_B, -1, -1, 16);
}

// skipTable4 = true : table 4 is left out (its shadow and chairs are drawn)
//                      so the customers can be drawn before its tabletop
static void drawStaticScene(bool skipTable4)
{
    rectFill(0, 0, REF_W, REF_H, K_FRAME);

    drawBrickWall();
    drawFloor();
    drawWindow(93);
    drawWindow(385);
    drawLights();
    drawPlant(42, 240);
    drawPlant(611, 240);

    drawKitchen();
    drawChef();
    drawKitchenCounter();

    // top row
    drawNormalTable(188, 247, 262, 82, 294);
    drawNormalTable(480, 247, 262, 381, 576);

    // bottom row
    drawNormalTable(188, 375, 388, 82, 294);

    // bottom-right table (customers sit here)
    drawTableShadow(T4_X, T4_Y, 53);
    drawChair(T4_CHAIR_L, T4_SEAT_Y, +1, 40);
    drawChair(T4_CHAIR_R, T4_SEAT_Y, -1, 40);

    if (!skipTable4)
        drawTable4Front();
}

// full still picture (public)
void drawRestaurantInterior()
{
    drawStaticScene(false);
    drawFrameBorder();
}

// =====================================================================
// 8. PEOPLE
// =====================================================================

#define K_HAIR_F  COLOR(146, 84, 60)
#define K_HAIR_M  COLOR(130, 76, 52)
#define K_SHIRT_F COLOR(208, 108, 130)
#define K_SHIRT_M COLOR(70, 124, 190)
#define K_JEANS   COLOR(98, 140, 190)
#define K_NAVY    COLOR(44, 56, 84)

// d = +1 : looks to the right,  d = -1 : looks to the left
static void drawHeadAndHair(float x, float hy, bool female, float d, bool chewing = false, bool mouthOpen = false)
{
    int hair = female ? K_HAIR_F : K_HAIR_M;

    rectFill(x - 4, hy + 12, x + 4, hy + 20, K_SKIN);          // neck
    ovalFill(x, hy, 13, 16, K_SKIN);                           // head

    ovalFill(x, hy - 9, 14, 9, hair);                          // hair on top
    ovalFill(x - d * 10, hy - 1, 5, 10, hair);                 // hair at the back

    if (female)
        ovalFill(x - d * 9, hy + 12, 6, 20, hair);             // long hair

    ovalFill(x + d * 6, hy + 1, 1.6f, 2, COLOR(40, 30, 30));   // eye
    if (chewing && mouthOpen)
        ovalFill(x + d * 6.5f, hy + 8, 2.2f, 2.8f, COLOR(115, 45, 48));
    else
        seg(x + d * 4, hy + 8, x + d * 9, hy + 8, COLOR(170, 90, 80), 1);
}

// sitting person, WITHOUT the arm (the arm is drawn after the table top)
static void drawSeatedBody(float x, float hy, bool female, float d, bool chewing = false, bool mouthOpen = false)
{
    int shirt = female ? K_SHIRT_F : K_SHIRT_M;
    int pants = female ? K_JEANS   : K_NAVY;
    int hair  = female ? K_HAIR_F  : K_HAIR_M;

    if (female)
        ovalFill(x - d * 8, hy + 16, 16, 30, hair);            // hair behind

    // thigh : lies ON the seat (its lower edge is the seat height)
    float thigh[8] = { x - d * 14, hy + 74, x + d * 54, hy + 76,
                       x + d * 54, hy + 90, x - d * 14, hy + 90 };
    polyFill(thigh, 4, pants);

    // lower leg and shoe
    rectFill(x + d * 36, hy + 88, x + d * 52, hy + 136, pants);

    float shoe[8] = { x + d * 32, hy + 136, x + d * 58, hy + 136,
                      x + d * 58, hy + 145, x + d * 32, hy + 145 };
    polyFill(shoe, 4, K_WHITE, COLOR(170, 170, 170));

    // body
    rectFill(x - 15, hy + 17, x + 15, hy + 80, shirt);
    ovalFill(x, hy + 19, 15, 6, shirt);

    drawHeadAndHair(x, hy, female, d, chewing, mouthOpen);
}

// the arm lies on the table top (so it is drawn after the table top)
static void drawSeatedArm(float x, float hy, bool female, float d, float lift)
{
    int shirt = female ? K_SHIRT_F : K_SHIRT_M;
    if (lift < 0) lift = 0;
    if (lift > 1) lift = 1;

    // The hand travels from the plate on the table to the customer's mouth.
    float handX = x + d * (48.0f - 34.0f * lift);
    float handY = hy + (62.0f - 43.0f * lift);
    float elbowX = x + d * (16.0f - 5.0f * lift);
    float elbowY = hy + (54.0f - 17.0f * lift);

    seg(x + d * 8, hy + 28, elbowX, elbowY, shirt, 8);
    seg(elbowX, elbowY, handX, handY, K_SKIN, 5);
    ovalFill(handX, handY, 3.8f, 3.8f, K_SKIN);
}

// walking person (side view) : step = animation counter for the legs
static void drawWalkingPerson(float x, float hy, bool female, int step, float d)
{
    float sw = ((step / 3) % 2 == 0) ? 6.0f : -6.0f;
    int shirt = female ? K_SHIRT_F : K_SHIRT_M;
    int pants = female ? K_JEANS   : K_NAVY;
    int hair  = female ? K_HAIR_F  : K_HAIR_M;

    if (female)
        ovalFill(x - d * 8, hy + 16, 16, 30, hair);

    seg(x - 5, hy + 76, x - 6 + sw, hy + 148, pants, 8);
    seg(x + 5, hy + 76, x + 6 - sw, hy + 148, pants, 8);
    ovalFill(x - 2 + sw + d * 4, hy + 151, 9, 3.5f, K_WHITE, COLOR(170, 170, 170));
    ovalFill(x + 2 - sw + d * 4, hy + 151, 9, 3.5f, K_WHITE, COLOR(170, 170, 170));

    rectFill(x - 15, hy + 17, x + 15, hy + 80, shirt);
    ovalFill(x, hy + 19, 15, 6, shirt);

    seg(x - 13, hy + 26, x - 15 - sw, hy + 62, shirt, 7);
    seg(x + 13, hy + 26, x + 15 + sw, hy + 62, shirt, 7);
    ovalFill(x - 15 - sw, hy + 64, 3.5f, 3.5f, K_SKIN);
    ovalFill(x + 15 + sw, hy + 64, 3.5f, 3.5f, K_SKIN);

    drawHeadAndHair(x, hy, female, d);
}

// ---- tablet ----
// big one: in the waiter's hands (front view)
static void drawTablet(float cx, float cy)
{
    rectFill(cx - 17, cy - 9, cx + 17, cy + 9, COLOR(28, 32, 38));
    rectFill(cx - 14, cy - 6, cx + 14, cy + 6, COLOR(104, 194, 214));
    seg(cx - 9, cy - 2, cx + 9, cy - 2, COLOR(60, 120, 140), 1);
    seg(cx - 9, cy + 2, cx + 5, cy + 2, COLOR(60, 120, 140), 1);
}

// small one: lying on the table (between the vase and the man's hand)
static void drawTabletSmall(float cx, float cy)
{
    rectFill(cx - 13, cy - 7, cx + 13, cy + 7, COLOR(28, 32, 38));
    rectFill(cx - 11, cy - 5, cx + 11, cy + 5, COLOR(104, 194, 214));
    seg(cx - 7, cy - 1, cx + 7, cy - 1, COLOR(60, 120, 140), 1);
}

// ---- waiter ----
#define POSE_WALKL 0     // walking to the LEFT  (side view, tablet in hand)
#define POSE_HOLD  1     // standing at the table, facing us, tablet in hands
#define POSE_PLACE 2     // leaning forward, tablet on the table
#define POSE_WALKR 3     // walking to the RIGHT (side view, empty hands)

// the waiter carries a tray with food (true) or the tablet (false)
static bool carryTray = false;

// tray with small domes, centre = cx, cy
static void drawTray(float cx, float cy)
{
    rectFill(cx - 20, cy - 2, cx + 20, cy + 2, COLOR(170, 172, 176));
    ovalFill(cx - 11, cy - 5, 6, 4, COLOR(235, 175, 70));
    ovalFill(cx + 2, cy - 5, 6, 4, COLOR(225, 120, 60));
    rectFill(cx + 11, cy - 12, cx + 16, cy - 2, COLOR(25, 70, 160));
}

// side view of the waiter.  d = +1 : looks to the right, -1 : to the left
static void drawWaiterSide(float x, float hy, float d, int step, bool carry)
{
    float sw = ((step / 3) % 2 == 0) ? 8.0f : -8.0f;

    // legs
    seg(x - 1, hy + 72, x - 1 + sw,  hy + 142, COLOR(40, 40, 48), 8);
    seg(x + 1, hy + 72, x + 1 - sw,  hy + 142, COLOR(40, 40, 48), 8);
    ovalFill(x + sw + d * 4,  hy + 146, 9, 4, K_BLACK);
    ovalFill(x - sw + d * 4,  hy + 146, 9, 4, K_BLACK);

    // far arm (behind the body)
    seg(x, hy + 28, x - d * sw * 0.8f, hy + 62, K_WHITE, 6);

    // body : white shirt + black vest on the front half
    rectFill(x - 10, hy + 17, x + 10, hy + 74, K_WHITE);
    if (d > 0) rectFill(x - 1, hy + 19, x + 10, hy + 66, COLOR(34, 34, 40));
    else       rectFill(x - 10, hy + 19, x + 1, hy + 66, COLOR(34, 34, 40));

    // neck, head (profile), hair, eye, nose
    rectFill(x - 4, hy + 12, x + 4, hy + 19, K_SKIN);
    ovalFill(x, hy, 12, 15, K_SKIN);
    ovalFill(x - d * 2, hy - 8, 12, 8, K_BLACK);
    ovalFill(x - d * 8, hy - 1, 5, 9, K_BLACK);
    ovalFill(x + d * 6, hy + 1, 1.5f, 2, COLOR(40, 30, 30));
    seg(x + d * 11, hy + 2, x + d * 14, hy + 6, K_SKIN, 2);

    // bow tie
    ovalFill(x + d * 3, hy + 21, 4, 3, K_RED);

    // near arm
    if (carry)
    {
        // forearm forward, tablet held in front of the body
        seg(x, hy + 28, x + d * 4, hy + 50, K_WHITE, 7);
        seg(x + d * 4, hy + 50, x + d * 17, hy + 52, K_WHITE, 7);
        if (carryTray)
            drawTray(x + d * 24, hy + 52);
        else
            rectFill(x + d * 13 - 1, hy + 40, x + d * 15 + 2, hy + 58, COLOR(28, 32, 38));
        ovalFill(x + d * 18, hy + 53, 3.5f, 3.5f, K_SKIN);
    }
    else
    {
        seg(x, hy + 28, x + d * sw * 0.8f, hy + 62, K_WHITE, 7);
        ovalFill(x + d * sw * 0.8f, hy + 64, 3.5f, 3.5f, K_SKIN);
    }
}

// front view.  lean = how far the head and chest are bent forward
static void drawWaiterFront(float x, float hy, float lean)
{
    float hy2 = hy + lean;

    seg(x - 6, hy + 72, x - 7, hy + 142, COLOR(40, 40, 48), 8);
    seg(x + 6, hy + 72, x + 7, hy + 142, COLOR(40, 40, 48), 8);
    ovalFill(x - 6, hy + 146, 8, 4, K_BLACK);
    ovalFill(x + 6, hy + 146, 8, 4, K_BLACK);

    rectFill(x - 15, hy2 + 17, x + 15, hy + 74, K_WHITE);
    float vest[8] = { x - 11, hy2 + 19, x + 11, hy2 + 19,
                      x + 10, hy + 66, x - 10, hy + 66 };
    polyFill(vest, 4, COLOR(34, 34, 40));

    float v[6] = { x - 5, hy2 + 19, x + 5, hy2 + 19, x, hy2 + 34 };
    polyFill(v, 3, K_WHITE);

    float bl[6] = { x - 8, hy2 + 19, x, hy2 + 23, x - 8, hy2 + 28 };
    float br[6] = { x + 8, hy2 + 19, x, hy2 + 23, x + 8, hy2 + 28 };
    polyFill(bl, 3, K_RED);
    polyFill(br, 3, K_RED);

    rectFill(x - 4, hy2 + 12, x + 4, hy2 + 19, K_SKIN);
    ovalFill(x, hy2, 13, 15, K_SKIN);
    ovalFill(x, hy2 - 8, 13, 8, K_BLACK);
    ovalFill(x - 11, hy2 - 2, 3, 7, K_BLACK);
    ovalFill(x - 4, hy2 + 1, 1.5f, 2, COLOR(40, 30, 30));
    ovalFill(x + 4, hy2 + 1, 1.5f, 2, COLOR(40, 30, 30));
}


// =====================================================================
// 9. ANIMATION VARIABLES AND ONE FRAME
// =====================================================================

// seats of table 4 (the customers sit face to face)
#define WOMAN_SEAT_X 394.0f
#define MAN_SEAT_X   566.0f
#define SEAT_HY      318.0f      // head height when sitting (legs rest on the seat)
#define WALK_HY      362.0f      // head height while walking on the free floor in front

// the waiter walks along the back, then comes to the far side of table 4
#define WAITER_WALK_HY  195.0f
#define WAITER_TABLE_HY 262.0f   // stands behind the table
#define WAITER_TURN_X   548.0f   // here he turns left / down towards the table
#define WAITER_X        505.0f   // where he stands at the table
#define TABLET_X        505.0f
#define TABLET_Y        372.0f   // on the table top

// walking speed (pixels of the 957 x 537 picture per frame)
#define WALK_SPEED   5
#define FRAME_DELAY  20

// person states
#define P_HIDDEN 0
#define P_WALK   1
#define P_SIT    2        // sitting down (moving to the seat)
#define P_SEATED 3

// waiter poses
#define POSE_WALKL 0      // walking to the LEFT  (side view, tablet / tray in hand)
#define POSE_HOLD  1      // standing at the table, facing us
#define POSE_PLACE 2      // leaning forward, tablet / food on the table
#define POSE_WALKR 3      // walking to the RIGHT (side view, empty hands)

static int   womanState = P_HIDDEN;
static float womanX = 1000, womanHy = WALK_HY, womanP = 0;

static int   manState = P_HIDDEN;
static float manX = 1090, manHy = WALK_HY, manP = 0;

static bool  waiterVisible = false;
static bool  tabletOnTable = false;
static bool  orderDone = false;          // the order was confirmed
static bool  foodOnTable = false;        // the dishes are on the table
static bool  eating = false;             // customers eat ("Yum!")
static bool  menuRequested = false;      // the tablet was clicked
static bool  exitScene = false;          // customers leave after the restaurant scene
static bool  customersLeaving = false;
static char  bannerText[100] = "";       // message at the bottom of the picture
static float waiterX = 960, waiterY = WAITER_WALK_HY, waiterLean = 0;
static int   waiterPose = POSE_WALKL;

static int   stepCounter = 0;
static int   pageVisible = 0;

// is this person already sitting (so we draw the sitting picture)?
static bool isSitting(int state, float p)
{
    return (state == P_SEATED) || (state == P_SIT && p >= 0.5f);
}

// mouse over the tablet ? (mouse position changed to 957 x 537 picture units)
static bool mouseOnTablet()
{
    float mx = (float)mousex() * REF_W / screenW;
    float my = (float)mousey() * REF_H / screenH;

    return (mx >= TABLET_X - 24 && mx <= TABLET_X + 24 &&
            my >= TABLET_Y - 16 && my <= TABLET_Y + 16);
}

// text bar at the bottom of the picture
static void drawBanner(const char* msg, int color)
{
    rectFill(330, 492, 630, 512, K_FRAME);

    char text[100];
    strcpy(text, msg);

    setbkcolor(K_FRAME);
    setcolor(color);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    settextjustify(CENTER_TEXT, CENTER_TEXT);
    outtextxy(U(480), V(502), text);
    settextjustify(LEFT_TEXT, TOP_TEXT);
    setbkcolor(BLACK);
}

// blinking frame around the tablet (the customer must click it)
static void drawTabletHint()
{
    bool hover = mouseOnTablet();
    int color = hover ? COLOR(255, 255, 255) : COLOR(255, 205, 70);

    if (hover || (stepCounter / 8) % 2 == 0)
    {
        rectLine(TABLET_X - 20, TABLET_Y - 11, TABLET_X + 20, TABLET_Y + 11, color);
        rectLine(TABLET_X - 21, TABLET_Y - 12, TABLET_X + 21, TABLET_Y + 12, color);
    }

    drawBanner("Click the tablet to open the menu", COLOR(255, 205, 70));
}

// speech bubble above a customer
static void drawBubble(float x, float y, const char* msg)
{
    rectFill(x - 22, y - 9, x + 22, y + 9, K_WHITE);
    rectLine(x - 22, y - 9, x + 22, y + 9, COLOR(120, 90, 70));

    float tail[6] = { x - 4, y + 9, x + 4, y + 9, x, y + 15 };
    polyFill(tail, 3, K_WHITE, COLOR(120, 90, 70));

    char text[40];
    strcpy(text, msg);

    setbkcolor(K_WHITE);
    setcolor(COLOR(40, 90, 50));
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    settextjustify(CENTER_TEXT, CENTER_TEXT);
    outtextxy(U(x), V(y), text);
    settextjustify(LEFT_TEXT, TOP_TEXT);
    setbkcolor(BLACK);
}

// the dishes of the order, small, on the table top
static void drawFoodOnTable()
{
    int count = 0;

    for (int i = 0; i < MENU_ITEM_COUNT; i++)
        if (boardQty[i] > 0)
            count++;

    int n = 0;

    for (int i = 0; i < MENU_ITEM_COUNT; i++)
    {
        if (boardQty[i] == 0)
            continue;

        float cx = 480;

        if (count > 1)
            cx = 446 + n * (68.0f / (count - 1));

        float cy = 381;
        n++;

        ovalFill(cx, cy + 2, 6.5f, 3, COLOR(245, 245, 240), COLOR(170, 170, 170));

        if (i < 4)
            ovalFill(cx, cy, 4.5f, 3, getMenuItemColor(i));
        else
            rectFill(cx - 2, cy - 7, cx + 2, cy + 1, getMenuItemColor(i));
    }
}

static float eatingHandLift(int offset)
{
    int phase = (stepCounter + offset) % 48;
    if (phase < 10) return phase / 10.0f;             // lift food to mouth
    if (phase < 29) return 1.0f;                     // bite / chew
    if (phase < 41) return 1.0f - (phase - 29) / 12.0f; // lower hand
    return 0.0f;                                    // reach for next bite
}

static bool mouthIsChewing(int offset)
{
    int phase = (stepCounter + offset) % 48;
    return phase >= 12 && phase < 29 && ((phase / 3) % 2 == 0);
}

static void renderFrame()
{
    int hidden = 1 - pageVisible;

    setactivepage(hidden);

    // 1. room, chairs, shadow of table 4
    drawStaticScene(true);

    // 2. waiter (he is BEHIND table 4, so he is drawn before its top)
    if (waiterVisible)
    {
        float x = waiterX, y = waiterY;

        if (waiterPose == POSE_WALKL)
            drawWaiterSide(x, y, -1, stepCounter, true);
        else if (waiterPose == POSE_WALKR)
            drawWaiterSide(x, y, +1, stepCounter, false);
        else
            drawWaiterFront(x, y, waiterLean);

        if (waiterPose == POSE_HOLD)
        {
            // both hands hold the tablet (or the tray) in front of the chest
            float sy = y + 27;

            seg(x - 13, sy, x - 14, y + 44, K_WHITE, 7);
            seg(x + 13, sy, x + 14, y + 44, K_WHITE, 7);

            if (carryTray)
                drawTray(x, y + 40);
            else
                drawTablet(x, y + 38);

            ovalFill(x - 14, y + 45, 3.5f, 3.5f, K_SKIN);
            ovalFill(x + 14, y + 45, 3.5f, 3.5f, K_SKIN);
        }
    }

    // 3. customers who are sitting (they sit on the chairs, beside the table)
    if (isSitting(womanState, womanP))
        drawSeatedBody(womanX, womanHy, true, +1, eating, mouthIsChewing(0));

    if (isSitting(manState, manP))
        drawSeatedBody(manX, manHy, false, -1, eating, mouthIsChewing(24));

    // 4. legs + top + flower showpiece of table 4
    drawTable4Front();

    // 5. things that lie ON the table top
    if (isSitting(womanState, womanP))
        drawSeatedArm(womanX, womanHy, true, +1, eating ? eatingHandLift(0) : 0.0f);

    if (isSitting(manState, manP))
        drawSeatedArm(manX, manHy, false, -1, eating ? eatingHandLift(24) : 0.0f);

    if (tabletOnTable)
        drawTabletSmall(TABLET_X, TABLET_Y);

    if (foodOnTable)
        drawFoodOnTable();

    if (waiterVisible && waiterPose == POSE_PLACE)
    {
        // arms bent forward, hands beside the tablet / food
        float sy = waiterY + waiterLean + 27;

        seg(waiterX - 13, sy, waiterX - 15, TABLET_Y - 4, K_WHITE, 7);
        seg(waiterX + 13, sy, waiterX + 15, TABLET_Y - 4, K_WHITE, 7);
        ovalFill(waiterX - 15, TABLET_Y - 2, 3.5f, 3.5f, K_SKIN);
        ovalFill(waiterX + 15, TABLET_Y - 2, 3.5f, 3.5f, K_SKIN);
    }

    // 6. customers who are still walking: they are on the free floor IN FRONT
    //    of the tables, so they are drawn over everything
    if (womanState == P_WALK || (womanState == P_SIT && womanP < 0.5f))
        drawWalkingPerson(womanX, womanHy, true, stepCounter, customersLeaving ? +1 : -1);

    if (manState == P_WALK || (manState == P_SIT && manP < 0.5f))
        drawWalkingPerson(manX, manHy, false, stepCounter + 3, customersLeaving ? +1 : -1);

    // 7. picture frame (hides everything outside the picture)
    drawFrameBorder();

    // 8. customers are eating
    if (eating)
    {
        drawBubble(womanX, womanHy - 30, (stepCounter / 12) % 2 == 0 ? "Yum!" : "Tasty!");
        drawBubble(manX, manHy - 30, (stepCounter / 12) % 2 == 0 ? "Tasty!" : "Yum!");
    }

    // 9. text at the bottom
    if (bannerText[0] != 0)
        drawBanner(bannerText, COLOR(255, 205, 70));
    else if (tabletOnTable && !orderDone)
        drawTabletHint();

    setvisualpage(hidden);
    pageVisible = hidden;
}

// =====================================================================
// 10. SCENE FLOW  (public)
// =====================================================================

// one step of "sitting down" : the person goes from the walking line to the seat
static float sitStep(float p)
{
    p = p + 1.0f / 14.0f;

    if (p > 1.0f)
        p = 1.0f;

    return p;
}

// Was the tablet clicked?  (also removes the click from the queue)
static bool tabletClicked()
{
    bool hit = false;

    if (!tabletOnTable || orderDone)
        return false;

    while (ismouseclick(WM_LBUTTONDOWN))
    {
        int cx, cy;

        getmouseclick(WM_LBUTTONDOWN, cx, cy);

        float mx = (float)cx * REF_W / screenW;
        float my = (float)cy * REF_H / screenH;

        if (mx >= TABLET_X - 24 && mx <= TABLET_X + 24 &&
            my >= TABLET_Y - 16 && my <= TABLET_Y + 16)
            hit = true;
    }

    return hit;
}

// shows the interior for some frames (customers wait)
static void waitFrames(int frames)
{
    for (int i = 0; i < frames; i++)
    {
        renderFrame();
        stepCounter++;
        delay(FRAME_DELAY);
    }
}

// ---------------------------------------------------------------------
// what happens after the order was confirmed
//   interior -> live kitchen -> serving -> eating -> bill -> completion
// ---------------------------------------------------------------------

static void waiterVisit(bool bringFood);

static void runAfterOrder()
{
    waiterVisible = false;
    orderDone = true;
    carryTray = false;

    // the order goes to the Digital Order Board of the kitchen
    boardNewOrder(menuQty, 4);

    // 1. back on the interior page : the customers wait for a moment
    strcpy(bannerText, "Order sent to the kitchen...");
    waitFrames(70);

    // 2. LIVE KITCHEN : the food is prepared
    bool served = runKitchen();

    bannerText[0] = 0;

    if (!served)
    {
        // order cancelled in the kitchen
        orderDone = false;
        clearmouseclick(WM_LBUTTONDOWN);
        return;
    }

    // 3. the waiter brings the food to table 4
    strcpy(bannerText, "Your food is coming...");
    waitFrames(20);
    carryTray = true;
    waiterVisit(true);
    carryTray = false;

    // 4. the customers eat
    strcpy(bannerText, "Enjoy your meal!");
    eating = true;
    waitFrames(170);
    eating = false;

    // 5. bill + payment
    bannerText[0] = 0;
    runBilling();

    // 6. order completion page
    bool again = runOrderComplete();

    foodOnTable = false;

    // CONTINUE returns the customers to the restaurant flow's exit sequence.
    // The user requested that customers leave and the Home Page appears again.
    (void)again;
    exitScene = true;

    clearmouseclick(WM_LBUTTONDOWN);
}

// the waiter walks to table 4, puts the tablet (or the food) on the table
// and leaves.  bringFood = false : tablet, the customer can click it
//                          true  : food (tray)
static void waiterVisit(bool bringFood)
{
    // 1. he comes from the right and walks SIDEWAYS (looking to the left)
    waiterVisible = true;
    waiterPose = POSE_WALKL;
    waiterLean = 0;
    waiterX = 960;
    waiterY = WAITER_WALK_HY;

    while (waiterX > WAITER_TURN_X)
    {
        renderFrame();
        waiterX = waiterX - WALK_SPEED - 1;
        stepCounter++;
        delay(FRAME_DELAY);
    }

    // 2. still side view : a little to the left and down to the far side of table 4
    while (waiterX > WAITER_X || waiterY < WAITER_TABLE_HY)
    {
        renderFrame();

        if (waiterX > WAITER_X)
            waiterX = waiterX - 3;

        if (waiterY < WAITER_TABLE_HY)
            waiterY = waiterY + 4;

        stepCounter++;
        delay(FRAME_DELAY);
    }

    waiterX = WAITER_X;
    waiterY = WAITER_TABLE_HY;

    // 3. he turns to the table (looks at us)
    waiterPose = POSE_HOLD;
    renderFrame();
    delay(500);

    // 4. he bends forward and puts the tablet / the food on the table
    waiterPose = POSE_PLACE;
    waiterLean = 12;

    if (bringFood)
        foodOnTable = true;
    else
        tabletOnTable = true;

    renderFrame();

    // (tablet) the customer can click it already, the waiter does not wait
    if (!bringFood)
    {
        for (int i = 0; i < 10; i++)
        {
            if (tabletClicked())
            {
                menuRequested = true;      // the menu is opened by the caller
                return;
            }

            renderFrame();
            delay(30);
        }
    }
    else
    {
        delay(500);
    }

    // 5. he straightens up, turns right and walks away SIDEWAYS
    waiterLean = 0;
    waiterPose = POSE_WALKR;

    while (waiterX < WAITER_TURN_X || waiterY > WAITER_WALK_HY)
    {
        if (!bringFood && tabletClicked())
        {
            menuRequested = true;
            return;
        }

        renderFrame();

        if (waiterX < WAITER_TURN_X)
            waiterX = waiterX + 3;

        if (waiterY > WAITER_WALK_HY)
            waiterY = waiterY - 4;

        stepCounter++;
        delay(FRAME_DELAY);
    }

    waiterY = WAITER_WALK_HY;

    while (waiterX < 960)
    {
        if (!bringFood && tabletClicked())
        {
            menuRequested = true;
            return;
        }

        renderFrame();
        waiterX = waiterX + WALK_SPEED + 1;
        stepCounter++;
        delay(FRAME_DELAY);
    }

    waiterVisible = false;
}

void runRestaurantInterior()
{
    // prepare both pages
    setactivepage(0);
    cleardevice();
    setactivepage(1);
    cleardevice();
    setvisualpage(0);
    pageVisible = 0;

    stepCounter = 0;
    waiterVisible = false;
    tabletOnTable = false;
    orderDone = false;
    foodOnTable = false;
    eating = false;
    exitScene = false;
    customersLeaving = false;
    menuRequested = false;
    carryTray = false;
    bannerText[0] = 0;
    waiterLean = 0;

    clearmouseclick(WM_LBUTTONDOWN);

    // Both come in TOGETHER from the right side, one behind the other, on the
    // free floor in front of the tables.  The woman goes first (her chair is
    // on the left), the man follows and sits on the nearer chair.
    womanState = P_WALK;
    womanX = 1000;
    womanHy = WALK_HY;
    womanP = 0;

    manState = P_WALK;
    manX = 1090;
    manHy = WALK_HY;
    manP = 0;

    renderFrame();
    delay(300);

    // 1. customers arrive and sit down on the chairs
    while (womanState != P_SEATED || manState != P_SEATED)
    {
        if (womanState == P_WALK)
        {
            womanX = womanX - WALK_SPEED;

            if (womanX <= WOMAN_SEAT_X)
            {
                womanX = WOMAN_SEAT_X;
                womanState = P_SIT;
            }
        }
        else if (womanState == P_SIT)
        {
            womanP = sitStep(womanP);
            womanHy = WALK_HY + (SEAT_HY - WALK_HY) * womanP;

            if (womanP >= 1.0f)
                womanState = P_SEATED;
        }

        if (manState == P_WALK)
        {
            manX = manX - WALK_SPEED;

            if (manX <= MAN_SEAT_X)
            {
                manX = MAN_SEAT_X;
                manState = P_SIT;
            }
        }
        else if (manState == P_SIT)
        {
            manP = sitStep(manP);
            manHy = WALK_HY + (SEAT_HY - WALK_HY) * manP;

            if (manP >= 1.0f)
                manState = P_SEATED;
        }

        renderFrame();
        stepCounter++;
        delay(FRAME_DELAY);
    }

    waitFrames(8);

    // 2. the waiter brings the tablet
    waiterVisit(false);

    // 3. the customers wait.  Tablet click = menu (order), ESC = leave
    while (!exitScene)
    {
        if (menuRequested || tabletClicked())
        {
            menuRequested = false;
            waiterVisible = false;

            if (runMenuOrder())
                runAfterOrder();

            clearmouseclick(WM_LBUTTONDOWN);
        }

        renderFrame();
        stepCounter++;

        if (kbhit())
        {
            int key = getch();

            if (key == 27)
                break;
        }

        delay(30);
    }

    // throw away clicks / keys that happened during the scene
    clearmouseclick(WM_LBUTTONDOWN);

    while (kbhit())
        getch();

    // Both customers stand up, turn to the RIGHT, and walk out through
    // the right-side entrance. Keep the rest of the restaurant unchanged.
    customersLeaving = true;
    eating = false;
    foodOnTable = false;
    tabletOnTable = false;
    waiterVisible = false;

    womanState = P_WALK;
    manState = P_WALK;
    womanHy = WALK_HY;
    manHy = WALK_HY;
    womanX = WOMAN_SEAT_X;
    manX = MAN_SEAT_X;
    womanP = manP = 0.0f;

    // Turn their bodies toward the exit before starting to walk.
    for (int turn = 0; turn < 8; ++turn)
    {
        renderFrame();
        stepCounter++;
        delay(FRAME_DELAY);
    }

    while (womanX < 1040.0f || manX < 1040.0f)
    {
        if (womanX < 1040.0f) womanX += WALK_SPEED;
        if (manX < 1040.0f) manX += WALK_SPEED;
        renderFrame();
        stepCounter++;
        delay(FRAME_DELAY);
    }

    womanState = P_HIDDEN;
    manState = P_HIDDEN;
    customersLeaving = false;
    renderFrame();
}
