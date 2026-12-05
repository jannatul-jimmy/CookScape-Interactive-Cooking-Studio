#ifndef ORDER_BOARD_H
#define ORDER_BOARD_H

// 5.6 Digital Kitchen Order Board
// shows the incoming order and the preparation status of every item

#include "menu_order.h"

#define ST_NONE    0      // item is not in the order
#define ST_WAITING 1      // waiting for the kitchen
#define ST_COOKING 2      // being prepared
#define ST_READY   3      // ready on the service counter
#define ST_SERVED  4      // brought to the table

extern int boardQty[MENU_ITEM_COUNT];        // quantity of every item of the order
extern int boardStatus[MENU_ITEM_COUNT];     // ST_...
extern int boardOrderNo;                     // number of the current order
extern int boardTable;                       // table of the current order

void boardNewOrder(const int* qty, int table);   // put a confirmed order on the board
void boardCancel();                               // remove the order
int  boardNextWaiting();                          // first item that waits, or -1
void boardSetStatus(int item, int status);
bool boardAllReady();                             // all items ready (or served)?
int  boardItemCount();                            // number of different items
int  boardReadyCount();                           // number of finished items

void drawOrderBoard(int x1, int y1, int x2, int y2, int frame);

#endif
