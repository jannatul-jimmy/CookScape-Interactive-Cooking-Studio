
#ifndef MENU_ORDER_H
#define MENU_ORDER_H

#define MENU_ITEM_COUNT 6

// Confirmed order quantities
extern int menuQty[MENU_ITEM_COUNT];

const char* getMenuItemName(int item);
int getMenuItemPrice(int item);
int getMenuItemColor(int item);
int getMenuTotal();

void drawFoodPicture(int item, int cx, int cy);

// Menu page
// true  = order confirmed
// false = BACK / ESC
bool runMenuOrder();

#endif
