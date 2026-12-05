#include <graphics.h>
#include <cstdio>

#include "../graphics/graphics_common.h"
#include "ui_common.h"
#include "menu_order.h"
#include "order_board.h"
#include "serving.h"

static int servedOrders = 0;

int servingOrdersServed()
{
    return servedOrders;
}

bool servingMatchOrder()
{
    // every ordered item must be finished (READY), nothing else is allowed
    for (int i = 0; i < MENU_ITEM_COUNT; i++)
    {
        if (boardQty[i] > 0 && boardStatus[i] != ST_READY)
            return false;

        if (boardQty[i] == 0 && boardStatus[i] != ST_NONE)
            return false;
    }

    for (int i = 0; i < MENU_ITEM_COUNT; i++)
        if (boardQty[i] > 0)
            boardSetStatus(i, ST_SERVED);

    servedOrders++;
    return true;
}

void drawServiceCounter(int x1, int y1, int x2, int y2, int frame)
{
    uiBox(x1, y1, x2, y2, COLOR(150, 155, 158), COLOR(95, 100, 104), 3);
    uiRect(x1 + 3, y1 + 3, x2 - 3, y1 + 26, COLOR(100, 106, 110));
    uiCenter((x1 + x2) / 2, y1 + 14, "SERVICE COUNTER", 1,
             COLOR(255, 255, 255), COLOR(100, 106, 110));

    int count = boardItemCount();

    if (count == 0)
        return;

    int cellW = (x2 - x1 - 10) / count;

    if (cellW > 70)
        cellW = 70;

    int startX = (x1 + x2) / 2 - cellW * count / 2;
    int n = 0;

    for (int i = 0; i < MENU_ITEM_COUNT; i++)
    {
        if (boardStatus[i] == ST_NONE)
            continue;

        int cx = startX + cellW * n + cellW / 2;
        int cy = y1 + 68;
        n++;

        // plate
        uiOval(cx, cy, 0, 8, 22, 7, COLOR(235, 235, 230));
        uiOval(cx, cy, 0, 6, 17, 5, COLOR(250, 250, 248));

        bool ready = (boardStatus[i] == ST_READY || boardStatus[i] == ST_SERVED);

        if (ready)
        {
            int c = getMenuItemColor(i);

            if (i < 4)
                uiOval(cx, cy, 0, -2, 14, 9, c);                  // food
            else
                uiBarU(cx, cy, -6, -20, 6, 6, c);                 // drink can
        }
        else if (boardStatus[i] == ST_COOKING && (frame / 12) % 2 == 0)
        {
            uiText(cx - 8, cy - 8, "...", 2, COLOR(60, 60, 60), COLOR(250, 250, 248));
        }

        char name[40];
        sprintf(name, "%s x%d", getMenuItemName(i), boardQty[i]);
        uiCenter(cx, y1 + 98, name, 1, COLOR(30, 30, 30), COLOR(150, 155, 158));

        if (boardStatus[i] == ST_COOKING)
            uiCenter(cx, y1 + 112, "cooking", 1, COLOR(20, 70, 140), COLOR(150, 155, 158));
        else if (ready)
            uiCenter(cx, y1 + 112, "READY", 1, COLOR(20, 110, 40), COLOR(150, 155, 158));
        else
            uiCenter(cx, y1 + 112, "waiting", 1, COLOR(120, 70, 20), COLOR(150, 155, 158));
    }
}
