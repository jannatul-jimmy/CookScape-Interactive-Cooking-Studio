#include <graphics.h>
#include "graphics_common.h"
#include "home_graphics.h"

// ---------------- LIGHTS ----------------

void drawLight(int x, int y)
{
    setcolor(COLOR(160, 125, 80));
    line(X(x), Y(0), X(x), Y(y));

    setfillstyle(SOLID_FILL, COLOR(235, 185, 100));
    fillellipse(X(x), Y(y + 20), RX(27), RY(15));

    setfillstyle(SOLID_FILL, COLOR(255, 220, 150));
    fillellipse(X(x), Y(y + 17), RX(16), RY(8));
}

// ---------------- TABLE ----------------

void drawTable(int x, int y)
{
    setcolor(COLOR(105, 57, 35));
    setlinestyle(SOLID_LINE, 0, 5);

    line(X(x - 35), Y(y + 12), X(x - 42), Y(y + 75));
    line(X(x + 35), Y(y + 12), X(x + 42), Y(y + 75));

    setfillstyle(SOLID_FILL, COLOR(125, 69, 42));
    fillellipse(X(x), Y(y), RX(70), RY(23));

    setcolor(COLOR(220, 160, 95));
    ellipse(X(x), Y(y), 0, 360, RX(70), RY(23));

    setfillstyle(SOLID_FILL, COLOR(245, 235, 210));
    fillellipse(X(x), Y(y - 3), RX(25), RY(11));

    setcolor(COLOR(190, 170, 130));
    ellipse(X(x), Y(y - 3), 0, 360, RX(25), RY(11));

    setfillstyle(SOLID_FILL, COLOR(220, 110, 40));
    fillellipse(X(x), Y(y - 5), RX(13), RY(6));
}

// ---------------- CHAIRS ----------------

void drawChair(int x, int y)
{
    setcolor(COLOR(155, 90, 48));
    setlinestyle(SOLID_LINE, 0, 6);

    line(X(x - 17), Y(y - 25), X(x + 17), Y(y - 25));
    line(X(x - 17), Y(y - 25), X(x - 17), Y(y + 5));
    line(X(x + 17), Y(y - 25), X(x + 17), Y(y + 5));

    line(X(x - 20), Y(y + 5), X(x + 20), Y(y + 5));

    line(X(x - 15), Y(y + 5), X(x - 20), Y(y + 40));
    line(X(x + 15), Y(y + 5), X(x + 20), Y(y + 40));
}

// ---------------- PLANTS ----------------

void drawPlant(int x, int y)
{
    setfillstyle(SOLID_FILL, COLOR(165, 75, 45));
    bar(X(x - 20), Y(y), X(x + 20), Y(y + 35));

    setcolor(COLOR(110, 55, 35));
    rectangle(X(x - 20), Y(y), X(x + 20), Y(y + 35));

    setfillstyle(SOLID_FILL, COLOR(65, 125, 70));

    fillellipse(X(x - 15), Y(y - 20), RX(14), RY(25));
    fillellipse(X(x + 15), Y(y - 20), RX(14), RY(25));
    fillellipse(X(x), Y(y - 40), RX(14), RY(26));
}

// ---------------- RESTAURANT INTERIOR BACKGROUND ----------------

void drawInterior()
{
    setfillstyle(SOLID_FILL, COLOR(47, 38, 34));
    bar(0, 0, screenW, Y(510));

    setfillstyle(SOLID_FILL, COLOR(83, 54, 40));
    bar(0, Y(510), screenW, screenH);

    setcolor(COLOR(155, 105, 65));
    line(0, Y(510), screenW, Y(510));

    setcolor(COLOR(105, 75, 52));
    rectangle(X(12), Y(12), X(988), Y(495));

    // Hanging lights
    drawLight(170, 95);
    drawLight(500, 70);
    drawLight(830, 95);

    // Left dining area
    drawChair(65, 285);
    drawTable(140, 290);
    drawChair(215, 285);

    drawChair(65, 425);
    drawTable(140, 430);
    drawChair(215, 425);

    // Right dining area
    drawChair(785, 285);
    drawTable(860, 290);
    drawChair(935, 285);

    drawChair(785, 425);
    drawTable(860, 430);
    drawChair(935, 425);

    // Plants
    drawPlant(45, 465);
    drawPlant(955, 465);
}

// ---------------- WELCOME TO COOKSCAPE TITLE ----------------

void drawCookScapeTitle()
{
    setbkcolor(COLOR(47, 38, 34));
    settextjustify(CENTER_TEXT, CENTER_TEXT);

    settextstyle(BOLD_FONT, HORIZ_DIR, 7);

    // WELCOME TO
    setcolor(COLOR(90, 40, 20));
    outtextxy(X(504), Y(183), (char*)"Welcome To");

    setcolor(COLOR(165, 75, 30));
    outtextxy(X(502), Y(180), (char*)"Welcome To");

    setcolor(COLOR(220, 135, 50));
    outtextxy(X(500), Y(177), (char*)"Welcome To");

    setcolor(COLOR(255, 190, 75));
    outtextxy(X(498), Y(174), (char*)"Welcome To");

    setcolor(COLOR(255, 225, 155));
    outtextxy(X(497), Y(172), (char*)"Welcome To");

    // COOKSCAPE
    setcolor(COLOR(90, 40, 20));
    outtextxy(X(504), Y(260), (char*)"CookScape");

    setcolor(COLOR(165, 75, 30));
    outtextxy(X(502), Y(257), (char*)"CookScape");

    setcolor(COLOR(220, 135, 50));
    outtextxy(X(500), Y(254), (char*)"COOKSCAPE");

    setcolor(COLOR(255, 190, 75));
    outtextxy(X(498), Y(251), (char*)"CookScape");

    setcolor(COLOR(255, 225, 155));
    outtextxy(X(497), Y(249), (char*)"CookScape");

    settextjustify(LEFT_TEXT, TOP_TEXT);
}

// ---------------- BUTTONS ----------------

void drawButton(int top, const char* label, bool hover, bool exitButton)
{
    int bottom = top + 75;

    int fillColor = hover
        ? COLOR(185, 105, 55)
        : (exitButton ? COLOR(100, 55, 42) : COLOR(65, 105, 85));

    setfillstyle(SOLID_FILL, fillColor);
    bar(X(310), Y(top), X(690), Y(bottom));

    setcolor(COLOR(235, 190, 120));
    setlinestyle(SOLID_LINE, 0, 4);
    rectangle(X(310), Y(top), X(690), Y(bottom));

    setbkcolor(fillColor);
    drawText(500, top + 38, label, 3, COLOR(255, 240, 210));
    setbkcolor(COLOR(47, 38, 34));
}

// ---------------- HOME SCREEN ----------------

void drawHomeScreen(bool hoverStart, bool hoverExit)
{
    drawInterior();

    drawCookScapeTitle();

    drawButton(330, "Start Restaurant", hoverStart, false);
    drawButton(435, "Exit", hoverExit, true);
}