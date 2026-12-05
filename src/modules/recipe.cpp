#include <cstdio>
#include <cstring>

#include "menu_order.h"
#include "recipe.h"

// items : 0 Pizza, 1 Sandwich, 2 Pancake, 3 Burger, 4 Pepsi, 5 Sprite

static const char* actionName[ACT_COUNT] =
{
    "Chop", "Mix", "Dough", "Arrange", "Stove", "Oven", "Plate"
};

static int recipeLen[MENU_ITEM_COUNT] = { 5, 4, 4, 4, 2, 2 };

static int recipeAct[MENU_ITEM_COUNT][5] =
{
    { ACT_DOUGH, ACT_CHOP,    ACT_ARRANGE, ACT_OVEN,  ACT_PLATE },   // Pizza
    { ACT_CHOP,  ACT_ARRANGE, ACT_STOVE,   ACT_PLATE, -1        },   // Sandwich
    { ACT_MIX,   ACT_STOVE,   ACT_ARRANGE, ACT_PLATE, -1        },   // Pancake
    { ACT_CHOP,  ACT_STOVE,   ACT_ARRANGE, ACT_PLATE, -1        },   // Burger
    { ACT_ARRANGE, ACT_PLATE, -1,          -1,        -1        },   // Pepsi
    { ACT_ARRANGE, ACT_PLATE, -1,          -1,        -1        }    // Sprite
};

static const char* recipeText[MENU_ITEM_COUNT][5] =
{
    { "Knead the dough", "Chop the vegetables", "Arrange sauce, cheese, toppings",
      "Bake in the oven", "Put the pizza on a plate" },

    { "Chop tomato and lettuce", "Arrange bread and filling",
      "Toast it on the stove", "Put the sandwich on a plate", "" },

    { "Mix flour, egg and milk", "Cook the batter on the stove",
      "Stack pancakes, add syrup", "Put the pancakes on a plate", "" },

    { "Chop lettuce and tomato", "Grill the patty on the stove",
      "Assemble the burger", "Put the burger on a plate", "" },

    { "Put ice in a glass, pour Pepsi", "Put the glass on the tray", "", "", "" },

    { "Put ice in a glass, pour Sprite", "Put the glass on the tray", "", "", "" }
};

const char* getActionName(int action)
{
    return actionName[action];
}

int getStageOfAction(int action)
{
    if (action == ACT_STOVE || action == ACT_OVEN)
        return STAGE_COOKING;

    if (action == ACT_PLATE)
        return STAGE_PLATING;

    return STAGE_PREP;
}

const char* getStageName(int stage)
{
    if (stage == STAGE_COOKING) return "COOKING";
    if (stage == STAGE_PLATING) return "PLATING";
    return "PREPARATION";
}

int getRecipeLength(int item)
{
    return recipeLen[item];
}

int getRecipeAction(int item, int step)
{
    return recipeAct[item][step];
}

const char* getRecipeHint(int item, int step)
{
    return recipeText[item][step];
}

bool recipeValidate(int item, int step, int action, char* message)
{
    int need = recipeAct[item][step];

    if (action == need)
    {
        strcpy(message, "");
        return true;
    }

    int needStage = getStageOfAction(need);
    int gotStage  = getStageOfAction(action);

    if (action == ACT_PLATE)
        sprintf(message, "Cannot plate yet - the food is not ready!");
    else if (needStage == STAGE_COOKING && gotStage == STAGE_PREP)
        sprintf(message, "Too late for %s - the food must be cooked now!",
                actionName[action]);
    else if (needStage == STAGE_PREP && gotStage == STAGE_COOKING)
        sprintf(message, "Too early for the %s - prepare the food first!",
                actionName[action]);
    else
        sprintf(message, "Invalid step! Now: %s", recipeText[item][step]);

    return false;
}
