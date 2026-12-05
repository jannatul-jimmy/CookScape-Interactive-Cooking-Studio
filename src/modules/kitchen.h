#ifndef KITCHEN_H
#define KITCHEN_H

// 5.8 Food Preparation and Cooking  ("LIVE KITCHEN" page)
//
// - the Digital Order Board shows the order
// - the kitchen takes the items one by one
// - the player does the recipe steps with the buttons
//   (chop, mix, dough, arrange, stove, oven, plate)
// - when all items are ready the order is served to the table
//
// returns true  = the food was served to the table
//         false = the order was cancelled (ESC)
bool runKitchen();

#endif
