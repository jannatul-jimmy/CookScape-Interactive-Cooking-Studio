#include <graphics.h>
#include <cstdio>

#include "../graphics/graphics_common.h"
#include "ui_common.h"
#include "menu_order.h"
#include "inventory.h"

static const char* ingName[ING_COUNT] =
{
    "Flour", "Cheese", "Veggies", "Meat", "Bread", "Eggs", "Syrup", "Pepsi", "Sprite"
};

// full stock
static int ingMax[ING_COUNT] = { 12, 12, 12, 8, 12, 10, 8, 10, 10 };
static int ingStock[ING_COUNT];
static bool ingStarted = false;
static int missingIng = -1;

// ingredients needed for ONE piece of every item
//                       Flour Cheese Veg Meat Bread Eggs Syrup Pepsi Sprite
static int needOf[MENU_ITEM_COUNT][ING_COUNT] =
{
    {   2,    2,    1,   0,    0,    0,   0,    0,    0 },     // Pizza
    {   0,    1,    1,   0,    2,    0,   0,    0,    0 },     // Sandwich
    {   1,    0,    0,   0,    0,    2,   1,    0,    0 },     // Pancake
    {   0,    1,    1,   1,    2,    0,   0,    0,    0 },     // Burger
    {   0,    0,    0,   0,    0,    0,   0,    1,    0 },     // Pepsi
    {   0,    0,    0,   0,    0,    0,   0,    0,    1 }      // Sprite
};

void inventoryReset()
{
    for (int i = 0; i < ING_COUNT; i++)
        ingStock[i] = ingMax[i];

    ingStarted = true;
    missingIng = -1;
}

const char* getIngredientName(int ing)
{
    return ingName[ing];
}

int getIngredientStock(int ing)
{
    if (!ingStarted)
        inventoryReset();

    return ingStock[ing];
}

bool inventoryCanMake(int item, int qty)
{
    if (!ingStarted)
        inventoryReset();

    for (int i = 0; i < ING_COUNT; i++)
    {
        if (ingStock[i] < needOf[item][i] * qty)
        {
            missingIng = i;
            return false;
        }
    }

    missingIng = -1;
    return true;
}

int inventoryMissing()
{
    return missingIng;
}

void inventoryUse(int item, int qty)
{
    if (!ingStarted)
        inventoryReset();

    for (int i = 0; i < ING_COUNT; i++)
        ingStock[i] = ingStock[i] - needOf[item][i] * qty;
}

void inventoryRestock()
{
    inventoryReset();
}

void drawInventoryPanel(int x1, int y1, int x2, int y2)
{
    if (!ingStarted)
        inventoryReset();

    uiBox(x1 - 4, y1 - 4, x2 + 4, y2 + 4, COLOR(125, 75, 48), COLOR(75, 40, 29), 2);
    uiRect(x1, y1, x2, y2, COLOR(34, 60, 48));

    uiCenter((x1 + x2) / 2, y1 + 16, "INGREDIENT STOCK", 2,
             COLOR(255, 255, 255), COLOR(34, 60, 48));

    int rowH = (y2 - y1 - 40) / ING_COUNT;

    for (int i = 0; i < ING_COUNT; i++)
    {
        int y = y1 + 36 + i * rowH;
        bool low = (ingStock[i] <= 2);

        uiText(x1 + 10, y + 2, ingName[i], 1, COLOR(225, 240, 225), COLOR(34, 60, 48));

        // bar
        int bx1 = x1 + 90;
        int bx2 = x2 - 40;
        int fill = (bx2 - bx1) * ingStock[i] / ingMax[i];

        uiRect(bx1, y + 2, bx2, y + rowH - 6, COLOR(20, 36, 28));

        if (fill > 0)
            uiRect(bx1, y + 2, bx1 + fill, y + rowH - 6,
                   low ? COLOR(220, 70, 60) : COLOR(90, 200, 110));

        char num[20];
        sprintf(num, "%d", ingStock[i]);
        uiText(x2 - 30, y + 2, num, 1,
               low ? COLOR(255, 130, 120) : COLOR(225, 240, 225), COLOR(34, 60, 48));
    }
}
