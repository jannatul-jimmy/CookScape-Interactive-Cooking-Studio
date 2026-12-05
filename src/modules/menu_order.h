#ifndef MENU_ORDER_H
#define MENU_ORDER_H

#define MENU_ITEM_COUNT 6

// confirmed order (filled by runMenuOrder, all 0 until an order is confirmed)
extern int menuQty[MENU_ITEM_COUNT];

const char* getMenuItemName(int item);
int         getMenuItemPrice(int item);
int         getMenuTotal();            // total price of the confirmed order

// shows the menu page.  returns true  = order confirmed
//                       returns false = customer pressed BACK / ESC
bool runMenuOrder();

#endif