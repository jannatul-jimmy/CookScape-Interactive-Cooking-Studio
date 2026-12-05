#ifndef SERVING_H
#define SERVING_H

// 5.10 Food Serving
// matches the finished food items with the order and serves them

// service counter: shows the dishes of the order (ready / waiting)
void drawServiceCounter(int x1, int y1, int x2, int y2, int frame);

// are all the finished items the same as the ordered items?  If yes the
// items are marked SERVED and the function returns true
bool servingMatchOrder();

int  servingOrdersServed();      // how many orders were served today

#endif
