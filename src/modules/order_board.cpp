#include <graphics.h>
#include <cstdio>

#include "../graphics/graphics_common.h"
#include "ui_common.h"
#include "order_board.h"

int boardQty[MENU_ITEM_COUNT]    = { 0, 0, 0, 0, 0, 0 };
int boardStatus[MENU_ITEM_COUNT] = { 0, 0, 0, 0, 0, 0 };
int boardOrderNo = 0;
int boardTable = 4;

static bool boardActive = false;

void boardNewOrder(const int* qty, int table)
{
    boardOrderNo++;
    boardTable = table;
    boardActive = true;

    for (int i = 0; i < MENU_ITEM_COUNT; i++)
    {
        boardQty[i] = qty[i];
        boardStatus[i] = (qty[i] > 0) ? ST_WAITING : ST_NONE;
    }
}

void boardCancel()
{
    boardActive = false;

    for (int i = 0; i < MENU_ITEM_COUNT; i++)
    {
        boardQty[i] = 0;
        boardStatus[i] = ST_NONE;
    }
}

int boardNextWaiting()
{
    for (int i = 0; i < MENU_ITEM_COUNT; i++)
        if (boardStatus[i] == ST_WAITING)
            return i;

    return -1;
}

void boardSetStatus(int item, int status)
{
    boardStatus[item] = status;
}

bool boardAllReady()
{
    if (!boardActive)
        return false;

    for (int i = 0; i < MENU_ITEM_COUNT; i++)
        if (boardStatus[i] == ST_WAITING || boardStatus[i] == ST_COOKING)
            return false;

    return true;
}

int boardItemCount()
{
    int n = 0;

    for (int i = 0; i < MENU_ITEM_COUNT; i++)
        if (boardStatus[i] != ST_NONE)
            n++;

    return n;
}

int boardReadyCount()
{
    int n = 0;

    for (int i = 0; i < MENU_ITEM_COUNT; i++)
        if (boardStatus[i] == ST_READY || boardStatus[i] == ST_SERVED)
            n++;

    return n;
}

void drawOrderBoard(int x1, int y1, int x2, int y2, int frame)
{
    // wooden frame + dark green board
    uiBox(x1 - 4, y1 - 4, x2 + 4, y2 + 4, COLOR(125, 75, 48), COLOR(75, 40, 29), 2);
    uiRect(x1, y1, x2, y2, COLOR(34, 60, 48));

    uiCenter((x1 + x2) / 2, y1 + 16, "DIGITAL ORDER BOARD", 2,
             COLOR(255, 255, 255), COLOR(34, 60, 48));

    setcolor(COLOR(200, 220, 200));
    line(X(x1 + 10), Y(y1 + 34), X(x2 - 10), Y(y1 + 34));

    if (!boardActive)
    {
        uiCenter((x1 + x2) / 2, (y1 + y2) / 2, "No orders yet", 2,
                 COLOR(170, 200, 170), COLOR(34, 60, 48));
        return;
    }

    char head[60];
    sprintf(head, "Order #%d      Table %d", boardOrderNo, boardTable);
    uiCenter((x1 + x2) / 2, y1 + 50, head, 2, COLOR(255, 215, 100), COLOR(34, 60, 48));

    int y = y1 + 74;

    for (int i = 0; i < MENU_ITEM_COUNT; i++)
    {
        if (boardStatus[i] == ST_NONE)
            continue;

        int rowBg = COLOR(48, 82, 66);

        uiRect(x1 + 8, y, x2 - 8, y + 36, rowBg);

        // blinking frame around the item that is being prepared
        if (boardStatus[i] == ST_COOKING && (frame / 12) % 2 == 0)
            uiOutline(x1 + 8, y, x2 - 8, y + 36, COLOR(255, 205, 70), 2);

        char name[60];
        sprintf(name, "%s  x%d", getMenuItemName(i), boardQty[i]);
        uiText(x1 + 16, y + 11, name, 2, COLOR(240, 250, 240), rowBg);

        const char* st = "WAITING";
        int stColor = COLOR(255, 183, 77);

        if (boardStatus[i] == ST_COOKING) { st = "COOKING"; stColor = COLOR(100, 181, 246); }
        if (boardStatus[i] == ST_READY)   { st = "READY";   stColor = COLOR(129, 220, 140); }
        if (boardStatus[i] == ST_SERVED)  { st = "SERVED";  stColor = COLOR(190, 190, 190); }

        uiText(x2 - 100, y + 14, st, 1, stColor, rowBg);

        y = y + 42;
    }
}
