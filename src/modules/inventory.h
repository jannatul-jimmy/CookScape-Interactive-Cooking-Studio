#ifndef INVENTORY_H
#define INVENTORY_H

// 5.7 Ingredient and Resource Management
// - stock of every ingredient
// - checks that an item can be made, uses the ingredients
// - shortage handling (restock)

#define ING_COUNT 9

void        inventoryReset();                    // full stock (called once)
const char* getIngredientName(int ing);
int         getIngredientStock(int ing);

// enough ingredients for "qty" pieces of "item" ?
// if not, inventoryMissing tells the first missing ingredient
bool        inventoryCanMake(int item, int qty);
int         inventoryMissing();

void        inventoryUse(int item, int qty);     // takes the ingredients
void        inventoryRestock();                  // refill everything

// stock board (green panel)
void        drawInventoryPanel(int x1, int y1, int x2, int y2);

#endif
