#include <graphics.h>
#include <conio.h>
#include <cmath>
#include <cstdio>
#include <cstring>

#include "../graphics/graphics_common.h"
#include "ui_common.h"
#include "menu_order.h"
#include "order_board.h"
#include "inventory.h"
#include "recipe.h"
#include "serving.h"
#include "kitchen.h"

// =====================================================
// KITCHEN STATE
// =====================================================

#define ACTION_FRAMES 45          // length of one cooking action

static int curItem = -1;          // item that is being made (-1 = none)
static int curStep = 0;           // step of its recipe
static int runAction = -1;        // action that is running now (-1 = none)
static int actionTimer = 0;

static char msgText[120];
static int  msgColor = 0;
static int  msgTimer = 0;

static bool shortage = false;     // not enough ingredients
static int  frame = 0;

static void setMessage(const char* text, int color, int time)
{
    strcpy(msgText, text);
    msgColor = color;
    msgTimer = time;
}

// =====================================================
// BUTTON POSITIONS (1000 x 700 screen)
// =====================================================

static int actX1(int a) { return 325 + a * 95; }
static int actX2(int a) { return 325 + a * 95 + 88; }

#define ACT_Y1 585
#define ACT_Y2 640

#define SERVE_X1 325
#define SERVE_Y1 585
#define SERVE_X2 985
#define SERVE_Y2 640

#define RESTOCK_X1 820
#define RESTOCK_Y1 648
#define RESTOCK_X2 985
#define RESTOCK_Y2 692

// stations on the counter (1000 x 700 screen)
#define BOARD_CX   410      // cutting board
#define BOWL_CX    520      // bowl / dough / plate
#define STOVE_CX   640      // stove
#define OVEN_CX    790      // oven (on the wall)
#define COUNTER_Y  300

static int actionColor(int a)
{
    if (a == ACT_CHOP)    return COLOR(90, 150, 70);
    if (a == ACT_MIX)     return COLOR(70, 130, 190);
    if (a == ACT_DOUGH)   return COLOR(190, 150, 80);
    if (a == ACT_ARRANGE) return COLOR(150, 90, 170);
    if (a == ACT_STOVE)   return COLOR(200, 90, 50);
    if (a == ACT_OVEN)    return COLOR(180, 60, 60);
    return COLOR(60, 150, 90);
}

// =====================================================
// DRAWING : KITCHEN ROOM
// =====================================================

static void drawKitchenRoom()
{
    // header
    uiRect(0, 0, 1000, 62, COLOR(28, 24, 24));
    uiCenter(500, 22, "LIVE KITCHEN", 4, COLOR(245, 235, 220), COLOR(28, 24, 24));
    uiCenter(500, 50, "Do the recipe steps in the right order     ESC = cancel order",
             1, COLOR(190, 180, 170), COLOR(28, 24, 24));

    // wall with tiles
    uiRect(325, 75, 985, COUNTER_Y, COLOR(112, 104, 100));
    setcolor(COLOR(95, 88, 85));
    setlinestyle(SOLID_LINE, 0, 1);

    for (int x = 325; x <= 985; x += 40)
        line(X(x), Y(75), X(x), Y(COUNTER_Y));

    for (int y = 75; y <= COUNTER_Y; y += 40)
        line(X(325), Y(y), X(985), Y(y));

    // hood above the stove
    int hood[8] = { X(585), Y(112), X(695), Y(112), X(725), Y(150), X(555), Y(150) };
    setfillstyle(SOLID_FILL, COLOR(140, 146, 150));
    setcolor(COLOR(100, 105, 110));
    fillpoly(4, hood);
    uiRect(625, 75, 655, 112, COLOR(125, 130, 135));

    // shelf with plates
    uiRect(345, 172, 500, 178, COLOR(120, 70, 45));
    uiOval(375, 172, 0, -4, 16, 5, COLOR(245, 245, 240));
    uiOval(415, 172, 0, -4, 16, 5, COLOR(245, 245, 240));
    uiOval(455, 172, 0, -4, 16, 5, COLOR(245, 245, 240));

    // oven on the wall
    uiBox(730, 120, 850, 290, COLOR(62, 62, 68), COLOR(35, 35, 40), 3);
    uiBox(745, 160, 835, 258, COLOR(30, 30, 34), COLOR(120, 120, 125), 2);
    uiOval(755, 140, 0, 0, 6, 6, COLOR(200, 200, 205));
    uiOval(790, 140, 0, 0, 6, 6, COLOR(200, 200, 205));
    uiOval(825, 140, 0, 0, 6, 6, COLOR(200, 200, 205));
    uiCenter(790, 272, "OVEN", 1, COLOR(210, 210, 215), COLOR(62, 62, 68));

    // steel counter
    uiRect(325, COUNTER_Y, 985, 430, COLOR(150, 155, 158));
    uiRect(325, COUNTER_Y, 985, COUNTER_Y + 10, COLOR(195, 200, 203));
    uiBox(345, 345, 490, 415, COLOR(135, 140, 143), COLOR(100, 104, 106), 2);
    uiBox(505, 345, 650, 415, COLOR(135, 140, 143), COLOR(100, 104, 106), 2);
    uiBox(665, 345, 810, 415, COLOR(135, 140, 143), COLOR(100, 104, 106), 2);
    uiBox(825, 345, 970, 415, COLOR(135, 140, 143), COLOR(100, 104, 106), 2);

    // cutting board
    uiBox(BOARD_CX - 60, COUNTER_Y - 6, BOARD_CX + 60, COUNTER_Y + 6,
          COLOR(205, 160, 100), COLOR(150, 105, 60), 2);

    // stove
    uiBox(STOVE_CX - 65, COUNTER_Y - 8, STOVE_CX + 65, COUNTER_Y + 6,
          COLOR(40, 40, 44), COLOR(20, 20, 24), 2);
    uiOval(STOVE_CX, COUNTER_Y - 2, -28, 0, 16, 3, COLOR(90, 90, 96));
    uiOval(STOVE_CX, COUNTER_Y - 2, 28, 0, 16, 3, COLOR(90, 90, 96));

    // bowl / working place
    uiOval(BOWL_CX, COUNTER_Y, 0, 0, 40, 5, COLOR(120, 125, 130));
}

// =====================================================
// DRAWING : CHEF
// =====================================================


static void drawChef(int action, int t)
{
    // Chef position changes slightly according to the active station.
    int cx = 560;
    int top = 150;

    int tx = cx + 35;
    int ty = 270;

    if (action == ACT_CHOP)
    {
        cx = 465;
        tx = BOARD_CX;
        ty = COUNTER_Y - 12;
    }
    else if (action == ACT_MIX || action == ACT_DOUGH ||
             action == ACT_ARRANGE || action == ACT_PLATE)
    {
        cx = 535;
        tx = BOWL_CX;
        ty = COUNTER_Y - 15;
    }
    else if (action == ACT_STOVE)
    {
        cx = 625;
        tx = STOVE_CX;
        ty = COUNTER_Y - 15;
    }
    else if (action == ACT_OVEN)
    {
        cx = 700;
        tx = OVEN_CX - 35;
        ty = 215;
    }

    // Natural body movement while working.
    float movement = (float)sin(t * 0.22f);
    int lean = 0;
    int bodyBob = 0;

    if (action >= 0)
    {
        lean = (int)(3.0f * movement);
        bodyBob = (int)(2.0f * sin(t * 0.45f));
    }

    // Body.
    uiBarU(cx, top, -25 + lean, 52,
           25 + lean, 150 + bodyBob, COLOR(245, 245, 240));

    uiBarU(cx, top, -25 + lean, 52,
           -17 + lean, 150 + bodyBob, COLOR(215, 215, 210));

    uiOval(cx, top, 0 + lean, 80 + bodyBob,
           25, 8, COLOR(245, 245, 240));

    // Coat buttons.
    for (int i = 0; i < 3; i++)
        uiOval(cx, top, -7 + lean, 88 + i * 20 + bodyBob,
               2, 2, COLOR(110, 110, 110));

    // Neck.
    uiBarU(cx, top, -7 + lean, 35,
           7 + lean, 52, COLOR(220, 165, 135));

    // Turn the head toward the active station instead of facing the viewer.
    int facing = (tx >= cx) ? 1 : -1;
    int headTurn = (action >= 0) ? facing * 5 : 0;

    uiOval(cx, top, headTurn, 22, 17, 20,
           COLOR(238, 190, 156));

    if (action >= 0)
    {
        // Show the near eye only to create a side-facing working profile.
        uiOval(cx, top, headTurn + facing * 7, 20, 2, 3,
               COLOR(40, 30, 30));
        uiLineU(cx, top, headTurn + facing * 12, 26,
                headTurn + facing * 16, 28, COLOR(170, 110, 90), 2);
    }
    else
    {
        uiOval(cx, top, -6, 20, 2, 3, COLOR(40, 30, 30));
        uiOval(cx, top, 6, 20, 2, 3, COLOR(40, 30, 30));
    }

    uiLineU(cx, top, headTurn - 5, 32,
            headTurn + 5, 32, COLOR(170, 90, 80), 2);

    // Chef hat.
    uiBarU(cx, top, -17, -2, 17, 8,
           COLOR(250, 250, 248));

    uiOval(cx, top, -12, -8, 10, 10,
           COLOR(250, 250, 248));

    uiOval(cx, top, 0, -14, 12, 12,
           COLOR(250, 250, 248));

    uiOval(cx, top, 12, -8, 10, 10,
           COLOR(250, 250, 248));

    // Shoulder and elbow positions.
    int shoulderX = cx + 22 + lean;
    int shoulderY = top + 68 + bodyBob;

    int elbowX = shoulderX + 25;
    int elbowY = shoulderY + 20;

    int handX = shoulderX + 45;
    int handY = shoulderY + 45;

    if (action >= 0)
    {
        float reach = 0.72f + 0.08f * movement;

        handX = shoulderX +
                (int)((tx - shoulderX) * reach);

        handY = shoulderY +
                (int)((ty - shoulderY) * reach);

        // Bent elbow: no more unnaturally straight arm.
        elbowX = (shoulderX + handX) / 2 + 12;
        elbowY = (shoulderY + handY) / 2 - 12;

        // Action-specific wrist movement.
        if (action == ACT_CHOP)
            handY += (int)(7 * sin(t * 0.8f));

        else if (action == ACT_MIX)
        {
            handX += (int)(9 * sin(t * 0.45f));
            handY += (int)(5 * cos(t * 0.45f));
        }
        else if (action == ACT_DOUGH)
            handX += (int)(12 * sin(t * 0.35f));

        else if (action == ACT_STOVE)
        {
            handX += (int)(7 * sin(t * 0.5f));
            handY += (int)(4 * cos(t * 0.5f));
        }
    }

    // Left arm bends naturally toward the body.
    int leftElbowX = cx - 43;
    int leftElbowY = top + 94;
    int leftHandX = cx - 35;
    int leftHandY = top + 126;

    if (action >= 0)
    {
        leftElbowX = cx - 37;
        leftElbowY = top + 94 + bodyBob;
        leftHandX = cx - 25;
        leftHandY = top + 120 + bodyBob;
    }

    // Left upper arm and forearm.
    uiLineU(cx, top, -24, 65,
            leftElbowX - cx, leftElbowY - top,
            COLOR(245, 245, 240), 9);

    uiLineU(cx, top, leftElbowX - cx, leftElbowY - top,
            leftHandX - cx, leftHandY - top,
            COLOR(245, 245, 240), 8);

    // Right upper arm.
    uiLineU(cx, top, shoulderX - cx, shoulderY - top,
            elbowX - cx, elbowY - top,
            COLOR(245, 245, 240), 10);

    // Right forearm.
    uiLineU(cx, top, elbowX - cx, elbowY - top,
            handX - cx, handY - top,
            COLOR(245, 245, 240), 8);

    // Elbow joints.
    uiOval(cx, top, elbowX - cx, elbowY - top,
           6, 6, COLOR(245, 245, 240));

    // Hands.
    uiOval(cx, top, handX - cx, handY - top,
           5, 5, COLOR(238, 190, 156));

    uiOval(cx, top, leftHandX - cx, leftHandY - top,
           5, 5, COLOR(238, 190, 156));
}

// =====================================================
// DRAWING : COOKING ANIMATIONS
// =====================================================

static void drawChop(int t)
{
    uiBox(BOARD_CX - 55, COUNTER_Y - 12, BOARD_CX + 55, COUNTER_Y + 5,
          COLOR(205, 160, 100), COLOR(145, 95, 55), 2);
    uiOval(BOARD_CX, COUNTER_Y, -12, -18, 10, 7, COLOR(220, 65, 55));
    uiOval(BOARD_CX, COUNTER_Y, 12, -18, 10, 7, COLOR(85, 165, 65));

    // The knife grip is placed at the chef's reaching hand and moves down
    // toward the vegetables on each chopping stroke.
    int stroke = (int)(10 * (0.5f + 0.5f * sin(t * 0.72f)));
    int gripX = BOARD_CX + 24;
    int gripY = COUNTER_Y - 58 - stroke;
    uiLineU(gripX, gripY, 0, 0, -12, 12, COLOR(125, 78, 45), 7);
    uiLineU(gripX - 12, gripY + 12, 0, 0, -23, 28 + stroke,
            COLOR(215, 222, 228), 5);
    uiLineU(gripX - 14, gripY + 14, 0, 0, -20, 25 + stroke,
            COLOR(255, 255, 255), 1);

    for (int i = 0; i < 6; i++)
        if (t > i * 6)
            uiOval(BOARD_CX, COUNTER_Y, -42 + i * 16, -8, 5, 4,
                   (i % 2 == 0) ? COLOR(220, 70, 60) : COLOR(90, 170, 70));
}

static void drawMix(int t)
{
    // bowl
    uiOval(BOWL_CX, COUNTER_Y, 0, -14, 38, 18, COLOR(240, 240, 235));
    uiOval(BOWL_CX, COUNTER_Y, 0, -22, 32, 8, COLOR(245, 215, 130));

    // spoon moves round
    int sx = (int)(14 * cos(t * 0.5));
    int sy = (int)(4 * sin(t * 0.5));

    uiLineU(BOWL_CX, COUNTER_Y, sx, -22 + sy, sx + 12, -70, COLOR(150, 100, 60), 4);
}

static void drawDough(int t)
{
    int wobble = (int)(6 * sin(t * 0.45));

    uiOval(BOWL_CX, COUNTER_Y, 0, -10, 32 + wobble, 14 - wobble / 2, COLOR(240, 225, 190));

    // flour dots
    for (int i = 0; i < 8; i++)
        uiOval(BOWL_CX, COUNTER_Y, -40 + i * 11, -3 + (i % 3) * 2, 2, 1, COLOR(255, 255, 255));

    // rolling pin
    int px = (int)(20 * sin(t * 0.3));
    uiBarU(BOWL_CX, COUNTER_Y, px - 30, -40, px + 30, -32, COLOR(190, 140, 80));
}

static void drawArrange(int item, int t)
{
    // Drinks: add ice to a glass before serving.
    if (item >= 4)
    {
        int glassTop = COUNTER_Y - 65;
        int iceDrop = (t % 18) < 9 ? (t % 18) : 18 - (t % 18);

        uiBox(BOWL_CX - 24, glassTop, BOWL_CX + 24, COUNTER_Y - 5,
              COLOR(205, 230, 235), COLOR(105, 160, 175), 2);
        uiRect(BOWL_CX - 19, glassTop + 24, BOWL_CX + 19, COUNTER_Y - 9,
               COLOR(165, 205, 225));

        for (int i = 0; i < 3; i++)
        {
            if (t > i * 9)
            {
                int iy = glassTop + 7 + ((iceDrop + i * 5) % 13);
                uiBox(BOWL_CX - 13 + i * 10, iy,
                      BOWL_CX - 5 + i * 10, iy + 8,
                      COLOR(245, 255, 255), COLOR(150, 190, 205), 1);
            }
        }
        uiCenter(BOWL_CX, COUNTER_Y + 18,
                 item == 4 ? "PEPSI + ICE" : "SPRITE + ICE",
                 1, COLOR(245, 245, 245), COLOR(60, 55, 52));
        return;
    }

    // Food: arrange ingredients on a preparation mat, not on a serving plate.
    uiBox(BOWL_CX - 55, COUNTER_Y - 48, BOWL_CX + 55, COUNTER_Y + 4,
          COLOR(225, 205, 170), COLOR(150, 115, 75), 2);
    int progress = t * 42 / ACTION_FRAMES;

    for (int i = 0; i < 5; i++)
    {
        int fromX = BOWL_CX - 42 + i * 21;
        int targetX = BOWL_CX - 20 + (i % 3) * 20;
        int x = fromX + (targetX - fromX) * progress / 42;
        int y = COUNTER_Y - 28 + (i % 2) * 12;
        uiOval(BOWL_CX, COUNTER_Y, x - BOWL_CX, y - COUNTER_Y, 8, 5,
               i % 2 ? COLOR(90, 165, 65) : COLOR(225, 125, 65));
    }
    uiCenter(BOWL_CX, COUNTER_Y + 18, "ARRANGING INGREDIENTS", 1,
             COLOR(245, 235, 220), COLOR(60, 55, 52));
}

static void drawStove(int t)
{
    // pan
    uiOval(STOVE_CX, COUNTER_Y, 0, -14, 34, 10, COLOR(40, 40, 44));
    uiOval(STOVE_CX, COUNTER_Y, 0, -16, 28, 7, COLOR(70, 70, 76));
    uiLineU(STOVE_CX, COUNTER_Y, 34, -14, 70, -22, COLOR(40, 40, 44), 6);

    // flames
    for (int i = 0; i < 5; i++)
    {
        int h = 8 + (int)(5 * sin(t * 0.7 + i * 1.7));

        uiOval(STOVE_CX, COUNTER_Y, -24 + i * 12, 2, 4, h / 2 + 2,
               (i % 2 == 0) ? COLOR(255, 150, 40) : COLOR(255, 215, 80));
    }

    // steam
    for (int i = 0; i < 3; i++)
    {
        int rise = (t * 2 + i * 14) % 44;

        uiOval(STOVE_CX, COUNTER_Y, -12 + i * 12, -30 - rise, 4, 4, COLOR(235, 235, 235));
    }
}

static void drawOven(int t)
{
    // glowing window
    uiRect(747, 162, 833, 256, COLOR(230, 120, 30));
    uiOval(OVEN_CX, 209, 0, 0, 30 + (t % 6), 20 + (t % 6), COLOR(255, 175, 60));

    // food inside
    uiOval(OVEN_CX, 215, 0, 12, 28, 8, COLOR(215, 160, 80));

    // timer bar
    int w = 86 * t / ACTION_FRAMES;

    uiRect(747, 262, 833, 268, COLOR(20, 20, 24));
    uiRect(747, 262, 747 + w, 268, COLOR(255, 200, 60));
}

static void drawPlateAction(int item, int t)
{
    // PLATE is a distinct finishing step: the completed food is lowered
    // onto a clean serving plate.
    float p = (float)t / ACTION_FRAMES;
    int foodY = (int)(-72 + 30 * p);

    uiOval(BOWL_CX, COUNTER_Y, 0, -5, 52, 12, COLOR(225, 230, 232));
    uiOval(BOWL_CX, COUNTER_Y, 0, -7, 44, 8, COLOR(250, 250, 248));
    uiOval(BOWL_CX, COUNTER_Y, 0, -7, 34, 5, COLOR(220, 225, 228));

    if (item < 4)
        drawFoodPicture(item, BOWL_CX, COUNTER_Y + foodY);
    else
    {
        uiBox(BOWL_CX - 25, COUNTER_Y - 70, BOWL_CX + 25, COUNTER_Y - 8,
              COLOR(190, 225, 235), COLOR(100, 155, 175), 2);
        uiRect(BOWL_CX - 20, COUNTER_Y - 38, BOWL_CX + 20, COUNTER_Y - 11,
               item == 4 ? COLOR(35, 80, 165) : COLOR(100, 190, 100));
        uiOval(BOWL_CX, COUNTER_Y, 0, -70, 25, 5, COLOR(225, 235, 238));
    }

    if ((t / 4) % 2 == 0)
    {
        uiOval(BOWL_CX, COUNTER_Y, -55, -48, 3, 3, COLOR(255, 240, 150));
        uiOval(BOWL_CX, COUNTER_Y, 56, -35, 3, 3, COLOR(255, 240, 150));
    }
}

// DRAWING : RECIPE CARD
// =====================================================

static void drawRecipeCard(int x1, int y1, int x2, int y2)
{
    uiBox(x1, y1, x2, y2, COLOR(255, 250, 235), COLOR(150, 100, 60), 3);

    if (curItem < 0)
    {
        if (boardAllReady())
            uiCenter((x1 + x2) / 2, (y1 + y2) / 2, "All items are ready!", 2,
                     COLOR(30, 120, 50), COLOR(255, 250, 235));
        else if (shortage)
            uiCenter((x1 + x2) / 2, (y1 + y2) / 2, "Ingredients are finished!", 2,
                     COLOR(200, 50, 40), COLOR(255, 250, 235));
        else
            uiCenter((x1 + x2) / 2, (y1 + y2) / 2, "Next item is coming...", 2,
                     COLOR(110, 90, 70), COLOR(255, 250, 235));
        return;
    }

    char title[80];
    sprintf(title, "RECIPE: %s x%d", getMenuItemName(curItem), boardQty[curItem]);
    uiText(x1 + 12, y1 + 8, title, 2, COLOR(70, 38, 28), COLOR(255, 250, 235));

    int len = getRecipeLength(curItem);

    for (int k = 0; k < len; k++)
    {
        int y = y1 + 34 + k * 17;
        char line1[100];
        int color = COLOR(120, 100, 80);

        if (k < curStep)
        {
            sprintf(line1, "[x] %d. %s", k + 1, getRecipeHint(curItem, k));
            color = COLOR(30, 130, 60);
        }
        else if (k == curStep)
        {
            sprintf(line1, ">>  %d. %s", k + 1, getRecipeHint(curItem, k));
            color = COLOR(205, 90, 20);
        }
        else
        {
            sprintf(line1, "[ ] %d. %s", k + 1, getRecipeHint(curItem, k));
        }

        uiText(x1 + 12, y, line1, 1, color, COLOR(255, 250, 235));
    }

    // stage
    int stage = STAGE_PREP;

    if (curStep < len)
        stage = getStageOfAction(getRecipeAction(curItem, curStep));

    char st[60];
    sprintf(st, "Stage: %s", getStageName(stage));
    uiText(x1 + 12, y2 - 18, st, 1, COLOR(20, 70, 140), COLOR(255, 250, 235));
}

// =====================================================
// DRAW THE WHOLE KITCHEN PAGE
// =====================================================

static void drawKitchenPage(int mx, int my)
{
    uiRect(0, 0, 1000, 700, COLOR(60, 55, 52));

    drawKitchenRoom();

    // station animations
    int t = ACTION_FRAMES - actionTimer;

    drawChef(runAction, t);

    if (runAction == ACT_CHOP)    drawChop(t);
    if (runAction == ACT_MIX)     drawMix(t);
    if (runAction == ACT_DOUGH)   drawDough(t);
    if (runAction == ACT_ARRANGE) drawArrange(curItem, t);
    if (runAction == ACT_STOVE)   drawStove(t);
    if (runAction == ACT_OVEN)    drawOven(t);
    if (runAction == ACT_PLATE)   drawPlateAction(curItem, t);

    // station name
    if (runAction >= 0)
    {
        char busy[60];
        sprintf(busy, "%s ...", getActionName(runAction));
        uiText(340, 82, busy, 2, COLOR(255, 215, 100), COLOR(112, 104, 100));
    }

    // left : order board and stock
    drawOrderBoard(15, 78, 310, 400, frame);
    drawInventoryPanel(15, 412, 310, 692);

    // recipe card and service counter
    drawRecipeCard(325, 440, 700, 575);
    drawServiceCounter(712, 440, 985, 575, frame);

    // buttons
    if (boardAllReady() && curItem < 0)
    {
        uiButton(SERVE_X1, SERVE_Y1, SERVE_X2, SERVE_Y2, "SERVE ORDER TO THE TABLE",
                 COLOR(50, 150, 70), COLOR(75, 180, 95),
                 uiInside(mx, my, SERVE_X1, SERVE_Y1, SERVE_X2, SERVE_Y2), 3);
    }
    else
    {
        for (int a = 0; a < ACT_COUNT; a++)
        {
            bool hover = uiInside(mx, my, actX1(a), ACT_Y1, actX2(a), ACT_Y2);

            uiButton(actX1(a), ACT_Y1, actX2(a), ACT_Y2, getActionName(a),
                     actionColor(a), COLOR(255, 175, 70), hover && runAction < 0, 2);
        }
    }

    // message line
    if (msgTimer > 0)
        uiText(330, 655, msgText, 2, msgColor, COLOR(60, 55, 52));

    if (shortage)
        uiButton(RESTOCK_X1, RESTOCK_Y1, RESTOCK_X2, RESTOCK_Y2, "RESTOCK",
                 COLOR(200, 120, 30), COLOR(230, 150, 50),
                 uiInside(mx, my, RESTOCK_X1, RESTOCK_Y1, RESTOCK_X2, RESTOCK_Y2), 2);
}

// =====================================================
// KITCHEN LOGIC
// =====================================================

// start the next waiting item (checks the ingredients first)
static void startNextItem()
{
    int item = boardNextWaiting();

    if (item < 0)
        return;

    if (!inventoryCanMake(item, boardQty[item]))
    {
        char text[120];
        sprintf(text, "Shortage: not enough %s for %s!",
                getIngredientName(inventoryMissing()), getMenuItemName(item));

        shortage = true;
        setMessage(text, COLOR(255, 120, 100), 100000);
        return;
    }

    inventoryUse(item, boardQty[item]);
    boardSetStatus(item, ST_COOKING);

    curItem = item;
    curStep = 0;

    char text[100];
    sprintf(text, "Start: %s x%d", getMenuItemName(item), boardQty[item]);
    setMessage(text, COLOR(255, 215, 100), 120);
}

// a button of the kitchen was pressed
static void doAction(int action)
{
    if (curItem < 0 || runAction >= 0)
        return;

    char reason[120];

    if (!recipeValidate(curItem, curStep, action, reason))
    {
        setMessage(reason, COLOR(255, 120, 100), 140);
        return;
    }

    runAction = action;
    actionTimer = ACTION_FRAMES;
    setMessage("", COLOR(255, 255, 255), 0);
}

// the running action has finished
static void finishAction()
{
    runAction = -1;
    curStep++;

    if (curStep >= getRecipeLength(curItem))
    {
        char text[100];

        boardSetStatus(curItem, ST_READY);
        sprintf(text, "%s x%d is READY on the service counter!",
                getMenuItemName(curItem), boardQty[curItem]);
        setMessage(text, COLOR(130, 230, 140), 150);

        curItem = -1;
    }
}

bool runKitchen()
{
    curItem = -1;
    curStep = 0;
    runAction = -1;
    actionTimer = 0;
    shortage = false;
    msgTimer = 0;
    frame = 0;

    uiFlush();

    while (true)
    {
        int mx = uiMouseX();
        int my = uiMouseY();

        // ---- take the next item of the order ----
        if (curItem < 0 && !shortage && !boardAllReady())
            startNextItem();

        // ---- draw ----
        uiBegin();
        drawKitchenPage(mx, my);
        uiEnd();

        // ---- running action ----
        if (runAction >= 0)
        {
            actionTimer--;

            if (actionTimer <= 0)
                finishAction();
        }

        if (msgTimer > 0 && msgTimer < 100000)
            msgTimer--;

        // ---- mouse ----
        int cx, cy;

        while (uiGetClick(&cx, &cy))
        {
            if (shortage &&
                uiInside(cx, cy, RESTOCK_X1, RESTOCK_Y1, RESTOCK_X2, RESTOCK_Y2))
            {
                inventoryRestock();
                shortage = false;
                setMessage("Ingredients refilled!", COLOR(130, 230, 140), 100);
            }

            if (boardAllReady() && curItem < 0)
            {
                if (uiInside(cx, cy, SERVE_X1, SERVE_Y1, SERVE_X2, SERVE_Y2))
                {
                    if (servingMatchOrder())
                    {
                        uiFlush();
                        return true;
                    }
                }
            }
            else
            {
                for (int a = 0; a < ACT_COUNT; a++)
                    if (uiInside(cx, cy, actX1(a), ACT_Y1, actX2(a), ACT_Y2))
                        doAction(a);
            }
        }

        // ---- keyboard ----
        if (kbhit())
        {
            int key = getch();

            if (key == 27)
            {
                boardCancel();
                uiFlush();
                return false;
            }
        }

        frame++;
        delay(20);
    }
}
