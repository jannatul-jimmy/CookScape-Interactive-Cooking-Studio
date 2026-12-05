#include <graphics.h>
#include <conio.h>
#include <cstring>

#include "../graphics/graphics_common.h"
#include "ui_common.h"

static int uiPage = 0;

void uiBegin()
{
    setactivepage(uiPage);
}

void uiEnd()
{
    setvisualpage(uiPage);
    uiPage = 1 - uiPage;
}

int uiUnit(int v)
{
    return v * screenH / 700;
}

void uiRect(int x1, int y1, int x2, int y2, int color)
{
    setfillstyle(SOLID_FILL, color);
    setcolor(color);
    bar(X(x1), Y(y1), X(x2), Y(y2));
}

void uiOutline(int x1, int y1, int x2, int y2, int color, int thick)
{
    setcolor(color);
    setlinestyle(SOLID_LINE, 0, thick);
    rectangle(X(x1), Y(y1), X(x2), Y(y2));
    setlinestyle(SOLID_LINE, 0, 1);
}

void uiBox(int x1, int y1, int x2, int y2, int fill, int border, int thick)
{
    uiRect(x1, y1, x2, y2, fill);
    uiOutline(x1, y1, x2, y2, border, thick);
}

void uiText(int x, int y, const char* msg, int size, int color, int bk)
{
    char text[120];
    strcpy(text, msg);

    setbkcolor(bk);
    setcolor(color);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, size);
    settextjustify(LEFT_TEXT, TOP_TEXT);
    outtextxy(X(x), Y(y), text);
    setbkcolor(BLACK);
}

void uiCenter(int x, int y, const char* msg, int size, int color, int bk)
{
    char text[120];
    strcpy(text, msg);

    setbkcolor(bk);
    setcolor(color);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, size);
    settextjustify(CENTER_TEXT, CENTER_TEXT);
    outtextxy(X(x), Y(y), text);
    settextjustify(LEFT_TEXT, TOP_TEXT);
    setbkcolor(BLACK);
}

void uiOval(int cx, int cy, int dx, int dy, int rx, int ry, int color)
{
    int rxs = uiUnit(rx);
    int rys = uiUnit(ry);

    if (rxs < 1) rxs = 1;
    if (rys < 1) rys = 1;

    setcolor(color);
    setfillstyle(SOLID_FILL, color);
    fillellipse(X(cx) + uiUnit(dx), Y(cy) + uiUnit(dy), rxs, rys);
}

void uiBarU(int cx, int cy, int dx1, int dy1, int dx2, int dy2, int color)
{
    setcolor(color);
    setfillstyle(SOLID_FILL, color);
    bar(X(cx) + uiUnit(dx1), Y(cy) + uiUnit(dy1),
        X(cx) + uiUnit(dx2), Y(cy) + uiUnit(dy2));
}

void uiLineU(int cx, int cy, int dx1, int dy1, int dx2, int dy2, int color, int thick)
{
    setcolor(color);
    setlinestyle(SOLID_LINE, 0, thick);
    line(X(cx) + uiUnit(dx1), Y(cy) + uiUnit(dy1),
         X(cx) + uiUnit(dx2), Y(cy) + uiUnit(dy2));
    setlinestyle(SOLID_LINE, 0, 1);
}

void uiButton(int x1, int y1, int x2, int y2, const char* label,
              int color, int hoverColor, bool hover, int size)
{
    int c = hover ? hoverColor : color;

    uiRect(x1 + 3, y1 + 4, x2 + 3, y2 + 4, COLOR(150, 120, 90));     // shadow
    uiRect(x1, y1, x2, y2, c);
    uiOutline(x1, y1, x2, y2, COLOR(60, 35, 25), 2);
    uiCenter((x1 + x2) / 2, (y1 + y2) / 2, label, size, COLOR(255, 255, 255), c);
}

bool uiInside(int mx, int my, int x1, int y1, int x2, int y2)
{
    return (mx >= x1 && mx <= x2 && my >= y1 && my <= y2);
}

int uiMouseX()
{
    return mousex() * 1000 / screenW;
}

int uiMouseY()
{
    return mousey() * 700 / screenH;
}

bool uiGetClick(int* x, int* y)
{
    if (!ismouseclick(WM_LBUTTONDOWN))
        return false;

    int cx, cy;
    getmouseclick(WM_LBUTTONDOWN, cx, cy);

    *x = cx * 1000 / screenW;
    *y = cy * 700 / screenH;
    return true;
}

void uiFlush()
{
    clearmouseclick(WM_LBUTTONDOWN);

    while (kbhit())
        getch();
}
