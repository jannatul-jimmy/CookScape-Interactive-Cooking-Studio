#ifndef RECIPE_H
#define RECIPE_H

// 5.9 Recipe and State Management
// - the steps of every recipe
// - checks that a step is allowed (invalid steps are refused)
// - cooking stage : PREPARATION -> COOKING -> PLATING

// kitchen actions (the buttons of the kitchen)
#define ACT_COUNT   7
#define ACT_CHOP    0
#define ACT_MIX     1
#define ACT_DOUGH   2
#define ACT_ARRANGE 3
#define ACT_STOVE   4
#define ACT_OVEN    5
#define ACT_PLATE   6

// cooking stages
#define STAGE_PREP    0
#define STAGE_COOKING 1
#define STAGE_PLATING 2

const char* getActionName(int action);
int         getStageOfAction(int action);
const char* getStageName(int stage);

int         getRecipeLength(int item);               // number of steps
int         getRecipeAction(int item, int step);     // action needed in this step
const char* getRecipeHint(int item, int step);       // text of the step

// is "action" allowed in step number "step" of the recipe of "item"?
// returns true if yes; if not, message gets the reason
bool        recipeValidate(int item, int step, int action, char* message);

#endif
