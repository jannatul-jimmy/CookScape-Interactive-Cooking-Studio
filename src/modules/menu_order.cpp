#include <graphics.h>
#include <conio.h>
#include <cstdio>
#include <cstring>

#include "../graphics/graphics_common.h"
#include "menu_order.h"

// =====================================================
// MENU DATA
// =====================================================

static const char* itemName[MENU_ITEM_COUNT] =
{
    "Pizza", "Sandwich", "Pancake", "Burger", "Pepsi", "Sprite"
};

static int itemPrice[MENU_ITEM_COUNT] =
{
    450, 180, 220, 250, 60, 60
};

// confirmed order
int menuQty[MENU_ITEM_COUNT] = { 0, 0, 0, 0, 0, 0 };

// quantity the customer is choosing right now
static int pickQty[MENU_ITEM_COUNT];

static int msgTimer = 0;        // "add at least one item" message time

// colour of the food (used for small pictures)
static int itemColor[MENU_ITEM_COUNT] =
{
    COLOR(235, 175, 70),  COLOR(225, 175, 100), COLOR(225, 170, 90),
    COLOR(230, 160, 70),  COLOR(25, 70, 160),   COLOR(30, 140, 60)
};

int getMenuItemColor(int item)
{
    return itemColor[item];
}

const char* getMenuItemName(int item)
{
    return itemName[item];
}

int getMenuItemPrice(int item)
{
    return itemPrice[item];
}

int getMenuTotal()
{
    int sum = 0;

    for (int i = 0; i < MENU_ITEM_COUNT; i++)
        sum = sum + menuQty[i] * itemPrice[i];

    return sum;
}

static int pickedTotal()
{
    int sum = 0;

    for (int i = 0; i < MENU_ITEM_COUNT; i++)
        sum = sum + pickQty[i] * itemPrice[i];

    return sum;
}

static int pickedCount()
{
    int sum = 0;

    for (int i = 0; i < MENU_ITEM_COUNT; i++)
        sum = sum + pickQty[i];

    return sum;
}

// =====================================================
// SMALL DRAWING FUNCTIONS (1000 x 700 coordinates)
// =====================================================

// uniform sizes for the food pictures (circles stay round)
static int US(int v)
{
    return v * screenH / 700;
}

static void mRect(int x1, int y1, int x2, int y2, int color)
{
    setfillstyle(SOLID_FILL, color);
    bar(X(x1), Y(y1), X(x2), Y(y2));
}

static void mOutline(int x1, int y1, int x2, int y2, int color, int thick)
{
    setcolor(color);
    setlinestyle(SOLID_LINE, 0, thick);
    rectangle(X(x1), Y(y1), X(x2), Y(y2));
    setlinestyle(SOLID_LINE, 0, 1);
}

// text, left aligned (x, y = top left)
static void mText(int x, int y, const char* msg, int size, int color, int bk)
{
    char text[100];
    strcpy(text, msg);

    setbkcolor(bk);
    setcolor(color);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, size);
    settextjustify(LEFT_TEXT, TOP_TEXT);
    outtextxy(X(x), Y(y), text);
    setbkcolor(BLACK);
}

// text, centred at x, y
static void mCenter(int x, int y, const char* msg, int size, int color, int bk)
{
    char text[100];
    strcpy(text, msg);

    setbkcolor(bk);
    setcolor(color);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, size);
    settextjustify(CENTER_TEXT, CENTER_TEXT);
    outtextxy(X(x), Y(y), text);
    settextjustify(LEFT_TEXT, TOP_TEXT);
    setbkcolor(BLACK);
}

// filled circle / ellipse around a point of the 1000 x 700 screen,
// dx, dy, rx, ry are in "uniform" units
static void mOval(int cx, int cy, int dx, int dy, int rx, int ry, int color)
{
    setcolor(color);
    setfillstyle(SOLID_FILL, color);
    fillellipse(X(cx) + US(dx), Y(cy) + US(dy), US(rx), US(ry));
}

static void mBar(int cx, int cy, int dx1, int dy1, int dx2, int dy2, int color)
{
    setcolor(color);
    setfillstyle(SOLID_FILL, color);
    bar(X(cx) + US(dx1), Y(cy) + US(dy1), X(cx) + US(dx2), Y(cy) + US(dy2));
}

static bool inside(int mx, int my, int x1, int y1, int x2, int y2)
{
    return (mx >= x1 && mx <= x2 && my >= y1 && my <= y2);
}

// button with hover colour
static void drawButton(int x1, int y1, int x2, int y2, const char* label,
                       int color, int hoverColor, bool hover, int size)
{
    mRect(x1 + 3, y1 + 4, x2 + 3, y2 + 4, COLOR(150, 120, 90));   // shadow
    mRect(x1, y1, x2, y2, hover ? hoverColor : color);
    mOutline(x1, y1, x2, y2, COLOR(60, 35, 25), 2);
    mCenter((x1 + x2) / 2, (y1 + y2) / 2, label, size, COLOR(255, 255, 255),
            hover ? hoverColor : color);
}

// =====================================================
// FOOD PICTURES
// =====================================================

static void drawPizza(int cx, int cy)
{
    mOval(cx, cy, 0, 0, 44, 44, COLOR(205, 145, 70));      // crust
    mOval(cx, cy, 0, 0, 37, 37, COLOR(250, 200, 80));      // cheese

    mOval(cx, cy, -14, -12, 7, 7, COLOR(190, 45, 40));     // pepperoni
    mOval(cx, cy, 14, -16, 7, 7, COLOR(190, 45, 40));
    mOval(cx, cy, 0, 4, 7, 7, COLOR(190, 45, 40));
    mOval(cx, cy, -18, 16, 7, 7, COLOR(190, 45, 40));
    mOval(cx, cy, 18, 14, 7, 7, COLOR(190, 45, 40));

    mOval(cx, cy, 6, -26, 3, 3, COLOR(70, 140, 60));       // green pieces
    mOval(cx, cy, -8, 26, 3, 3, COLOR(70, 140, 60));
    mOval(cx, cy, -28, 0, 3, 3, COLOR(70, 140, 60));
    mOval(cx, cy, 28, -2, 3, 3, COLOR(70, 140, 60));

    // cut lines
    setcolor(COLOR(205, 145, 70));
    setlinestyle(SOLID_LINE, 0, 2);
    line(X(cx) - US(37), Y(cy), X(cx) + US(37), Y(cy));
    line(X(cx), Y(cy) - US(37), X(cx), Y(cy) + US(37));
    setlinestyle(SOLID_LINE, 0, 1);
}

static void drawSandwich(int cx, int cy)
{
    mBar(cx, cy, -40, 18, 40, 32, COLOR(210, 160, 90));            // bottom bread
    mBar(cx, cy, -42, 8, 42, 18, COLOR(235, 130, 140));            // ham
    mBar(cx, cy, -38, 2, 38, 8, COLOR(250, 205, 70));              // cheese
    mBar(cx, cy, -42, -6, 42, 2, COLOR(90, 170, 70));              // lettuce
    mBar(cx, cy, -36, -12, 36, -6, COLOR(210, 60, 50));            // tomato
    mOval(cx, cy, 0, -18, 42, 14, COLOR(225, 175, 100));           // top bread
    mBar(cx, cy, -42, -18, 42, -12, COLOR(225, 175, 100));

    mOval(cx, cy, -14, -24, 3, 2, COLOR(250, 235, 190));           // seeds
    mOval(cx, cy, 6, -27, 3, 2, COLOR(250, 235, 190));
    mOval(cx, cy, 22, -22, 3, 2, COLOR(250, 235, 190));
}

static void drawPancake(int cx, int cy)
{
    // plate
    mOval(cx, cy, 0, 26, 52, 12, COLOR(240, 240, 235));

    // three pancakes
    mOval(cx, cy, 0, 14, 40, 11, COLOR(190, 125, 60));
    mOval(cx, cy, 0, 8, 40, 11, COLOR(225, 170, 90));
    mOval(cx, cy, 0, 0, 40, 11, COLOR(190, 125, 60));
    mOval(cx, cy, 0, -6, 40, 11, COLOR(225, 170, 90));
    mOval(cx, cy, 0, -14, 40, 11, COLOR(190, 125, 60));
    mOval(cx, cy, 0, -20, 40, 11, COLOR(235, 185, 105));

    // syrup and butter
    mOval(cx, cy, 0, -20, 28, 7, COLOR(120, 60, 25));
    mBar(cx, cy, -10, -28, 8, -20, COLOR(255, 235, 120));
    mBar(cx, cy, 24, -20, 30, -4, COLOR(120, 60, 25));
}

static void drawBurger(int cx, int cy)
{
    mOval(cx, cy, 0, 22, 40, 10, COLOR(215, 150, 75));             // bottom bun
    mBar(cx, cy, -40, 12, 40, 22, COLOR(215, 150, 75));
    mBar(cx, cy, -42, 2, 42, 12, COLOR(110, 60, 35));              // patty
    mBar(cx, cy, -44, -4, 44, 2, COLOR(250, 200, 60));             // cheese
    mOval(cx, cy, 0, -6, 46, 5, COLOR(90, 170, 70));               // lettuce
    mOval(cx, cy, 0, -8, 40, 18, COLOR(230, 160, 70));             // top bun
    mBar(cx, cy, -40, -8, 40, -4, COLOR(230, 160, 70));

    mOval(cx, cy, -16, -18, 3, 2, COLOR(255, 240, 200));           // seeds
    mOval(cx, cy, 0, -23, 3, 2, COLOR(255, 240, 200));
    mOval(cx, cy, 16, -18, 3, 2, COLOR(255, 240, 200));
}

static void drawCan(int cx, int cy, int body, int band, int bandText,
                    const char* name)
{
    mOval(cx, cy, 0, 38, 22, 7, COLOR(170, 175, 180));             // bottom
    mBar(cx, cy, -22, -36, 22, 38, body);                          // body
    mBar(cx, cy, -22, -4, 22, 14, band);                           // band
    mOval(cx, cy, 0, -36, 22, 7, COLOR(215, 220, 225));            // top
    mOval(cx, cy, 0, -36, 14, 4, COLOR(150, 155, 160));
    mBar(cx, cy, -18, -30, -14, 34, COLOR(255, 255, 255));         // shine

    mCenter(cx, cy + 5, name, 1, bandText, band);
}

static void drawPepsi(int cx, int cy)
{
    drawCan(cx, cy, COLOR(25, 70, 160), COLOR(255, 255, 255),
            COLOR(25, 70, 160), "PEPSI");

    // round logo
    mOval(cx, cy, 0, -20, 11, 11, COLOR(255, 255, 255));
    mOval(cx, cy, 0, -23, 9, 6, COLOR(215, 40, 50));
    mOval(cx, cy, 0, -16, 9, 5, COLOR(25, 70, 160));
}

static void drawSprite(int cx, int cy)
{
    drawCan(cx, cy, COLOR(30, 140, 60), COLOR(245, 230, 70),
            COLOR(30, 120, 50), "SPRITE");

    // lemon pieces
    mOval(cx, cy, 0, -22, 8, 8, COLOR(245, 230, 70));
    mOval(cx, cy, 0, -22, 5, 5, COLOR(150, 210, 80));
}

void drawFoodPicture(int item, int cx, int cy)
{
    if (item == 0) drawPizza(cx, cy);
    if (item == 1) drawSandwich(cx, cy);
    if (item == 2) drawPancake(cx, cy);
    if (item == 3) drawBurger(cx, cy);
    if (item == 4) drawPepsi(cx, cy);
    if (item == 5) drawSprite(cx, cy);
}

// =====================================================
// MENU PAGE LAYOUT
// =====================================================

#define CARD_W 300
#define CARD_H 225

static int cardX(int item)
{
    return 35 + (item % 3) * (CARD_W + 15);
}

static int cardY(int item)
{
    return 100 + (item / 3) * (CARD_H + 15);
}

// minus / plus button of a card
static void minusBtn(int item, int* x1, int* y1, int* x2, int* y2)
{
    *x1 = cardX(item) + 50;
    *y1 = cardY(item) + 178;
    *x2 = *x1 + 50;
    *y2 = *y1 + 36;
}

static void plusBtn(int item, int* x1, int* y1, int* x2, int* y2)
{
    *x1 = cardX(item) + CARD_W - 100;
    *y1 = cardY(item) + 178;
    *x2 = *x1 + 50;
    *y2 = *y1 + 36;
}

// bottom buttons
#define BACK_X1 560
#define BACK_Y1 600
#define BACK_X2 740
#define BACK_Y2 672

#define OK_X1 760
#define OK_Y1 600
#define OK_X2 970
#define OK_Y2 672

static void drawMenuPage(int mx, int my)
{
    // background
    mRect(0, 0, 1000, 700, COLOR(250, 238, 215));

    // header
    mRect(0, 0, 1000, 78, COLOR(70, 38, 28));
    mRect(0, 78, 1000, 84, COLOR(235, 175, 75));
    mCenter(500, 30, "DIGITAL MENU", 4, COLOR(255, 205, 100), COLOR(70, 38, 28));
    mCenter(500, 60, "Choose your food, add the amount and confirm your order",
            1, COLOR(240, 225, 200), COLOR(70, 38, 28));

    // food cards
    for (int i = 0; i < MENU_ITEM_COUNT; i++)
    {
        int x = cardX(i);
        int y = cardY(i);
        bool chosen = (pickQty[i] > 0);

        mRect(x + 4, y + 5, x + CARD_W + 4, y + CARD_H + 5, COLOR(205, 180, 150));
        mRect(x, y, x + CARD_W, y + CARD_H, COLOR(255, 250, 238));
        mOutline(x, y, x + CARD_W, y + CARD_H,
                 chosen ? COLOR(60, 150, 70) : COLOR(150, 100, 60),
                 chosen ? 4 : 2);

        // picture area
        mRect(x + 8, y + 8, x + CARD_W - 8, y + 112, COLOR(250, 232, 200));
        drawFoodPicture(i, x + CARD_W / 2, y + 60);

        // name + price
        mCenter(x + CARD_W / 2, y + 128, itemName[i], 3, COLOR(70, 38, 28),
                COLOR(255, 250, 238));

        char price[40];
        sprintf(price, "Tk %d", itemPrice[i]);
        mCenter(x + CARD_W / 2, y + 156, price, 2, COLOR(205, 95, 30),
                COLOR(255, 250, 238));

        // - amount +
        int ax1, ay1, ax2, ay2;

        minusBtn(i, &ax1, &ay1, &ax2, &ay2);
        drawButton(ax1, ay1, ax2, ay2, "-", COLOR(200, 70, 60),
                   COLOR(225, 95, 85), inside(mx, my, ax1, ay1, ax2, ay2), 3);

        plusBtn(i, &ax1, &ay1, &ax2, &ay2);
        drawButton(ax1, ay1, ax2, ay2, "+", COLOR(60, 150, 70),
                   COLOR(85, 180, 95), inside(mx, my, ax1, ay1, ax2, ay2), 3);

        char qty[20];
        sprintf(qty, "%d", pickQty[i]);
        mCenter(x + CARD_W / 2, y + 196, qty, 3, COLOR(70, 38, 28),
                COLOR(255, 250, 238));
    }

    // bottom bar
    mRect(0, 585, 1000, 700, COLOR(70, 38, 28));

    char line1[80];
    char line2[80];

    sprintf(line1, "Items: %d", pickedCount());
    sprintf(line2, "Total: Tk %d", pickedTotal());

    mText(40, 603, line1, 2, COLOR(240, 225, 200), COLOR(70, 38, 28));
    mText(40, 635, line2, 3, COLOR(255, 205, 100), COLOR(70, 38, 28));

    drawButton(BACK_X1, BACK_Y1, BACK_X2, BACK_Y2, "BACK",
               COLOR(130, 100, 80), COLOR(160, 125, 100),
               inside(mx, my, BACK_X1, BACK_Y1, BACK_X2, BACK_Y2), 2);

    drawButton(OK_X1, OK_Y1, OK_X2, OK_Y2, "CONFIRM ORDER",
               COLOR(50, 150, 70), COLOR(75, 180, 95),
               inside(mx, my, OK_X1, OK_Y1, OK_X2, OK_Y2), 2);

    if (msgTimer > 0)
        mCenter(400, 636, "Please add at least one item!", 2,
                COLOR(255, 120, 100), COLOR(70, 38, 28));
}

// =====================================================
// ORDER CONFIRMED PAGE
// =====================================================

static void drawConfirmPage(int mx, int my)
{
    mRect(0, 0, 1000, 700, COLOR(232, 245, 233));

    // green circle with a tick
    setcolor(COLOR(27, 94, 32));
    setfillstyle(SOLID_FILL, COLOR(60, 160, 70));
    fillellipse(X(500), Y(95), US(48), US(48));

    setcolor(COLOR(255, 255, 255));
    setlinestyle(SOLID_LINE, 0, 6);
    line(X(500) - US(24), Y(95), X(500) - US(8), Y(95) + US(18));
    line(X(500) - US(8), Y(95) + US(18), X(500) + US(26), Y(95) - US(18));
    setlinestyle(SOLID_LINE, 0, 1);

    mCenter(500, 175, "ORDER CONFIRMED!", 5, COLOR(27, 94, 32), COLOR(232, 245, 233));

    // receipt
    mRect(260, 215, 740, 560, COLOR(255, 255, 255));
    mOutline(260, 215, 740, 560, COLOR(60, 150, 70), 3);

    mText(290, 232, "Item", 2, COLOR(90, 60, 40), COLOR(255, 255, 255));
    mText(520, 232, "Qty", 2, COLOR(90, 60, 40), COLOR(255, 255, 255));
    mText(630, 232, "Amount", 2, COLOR(90, 60, 40), COLOR(255, 255, 255));

    int y = 270;

    for (int i = 0; i < MENU_ITEM_COUNT; i++)
    {
        if (menuQty[i] == 0)
            continue;

        char qty[20];
        char amount[40];

        sprintf(qty, "%d", menuQty[i]);
        sprintf(amount, "Tk %d", menuQty[i] * itemPrice[i]);

        mText(290, y, itemName[i], 2, COLOR(70, 38, 28), COLOR(255, 255, 255));
        mText(530, y, qty, 2, COLOR(70, 38, 28), COLOR(255, 255, 255));
        mText(630, y, amount, 2, COLOR(70, 38, 28), COLOR(255, 255, 255));

        y = y + 38;
    }

    char total[60];
    sprintf(total, "TOTAL:  Tk %d", getMenuTotal());

    mRect(290, 505, 710, 508, COLOR(150, 100, 60));
    mText(290, 520, total, 3, COLOR(205, 95, 30), COLOR(255, 255, 255));

    mCenter(500, 595, "Thank you! Your food will be served soon.", 2,
            COLOR(27, 94, 32), COLOR(232, 245, 233));

    drawButton(400, 622, 600, 684, "OK", COLOR(50, 150, 70),
               COLOR(75, 180, 95), inside(mx, my, 400, 622, 600, 684), 3);
}

// =====================================================
// PAGE LOOPS (public function at the end)
// =====================================================

static int menuPage = 0;

static void showPage()
{
    setvisualpage(menuPage);
    menuPage = 1 - menuPage;
}

// order confirmed screen : waits for OK / click / Enter / ESC
static void runConfirmPage()
{
    while (true)
    {
        int mx = mousex() * 1000 / screenW;
        int my = mousey() * 700 / screenH;

        setactivepage(menuPage);
        drawConfirmPage(mx, my);
        showPage();

        if (ismouseclick(WM_LBUTTONDOWN))
        {
            int cx, cy;

            getmouseclick(WM_LBUTTONDOWN, cx, cy);

            cx = cx * 1000 / screenW;
            cy = cy * 700 / screenH;

            if (inside(cx, cy, 400, 622, 600, 684))
                break;
        }

        if (kbhit())
        {
            int key = getch();

            if (key == 13 || key == 27)
                break;
        }

        delay(20);
    }
}

bool runMenuOrder()
{
    bool confirmed = false;

    for (int i = 0; i < MENU_ITEM_COUNT; i++)
        pickQty[i] = 0;

    msgTimer = 0;
    clearmouseclick(WM_LBUTTONDOWN);

    while (true)
    {
        int mx = mousex() * 1000 / screenW;
        int my = mousey() * 700 / screenH;

        setactivepage(menuPage);
        drawMenuPage(mx, my);
        showPage();

        if (msgTimer > 0)
            msgTimer--;

        // ---------------- mouse click ----------------
        if (ismouseclick(WM_LBUTTONDOWN))
        {
            int cx, cy;

            getmouseclick(WM_LBUTTONDOWN, cx, cy);

            cx = cx * 1000 / screenW;
            cy = cy * 700 / screenH;

            // + and - buttons
            for (int i = 0; i < MENU_ITEM_COUNT; i++)
            {
                int x1, y1, x2, y2;

                minusBtn(i, &x1, &y1, &x2, &y2);

                if (inside(cx, cy, x1, y1, x2, y2) && pickQty[i] > 0)
                    pickQty[i]--;

                plusBtn(i, &x1, &y1, &x2, &y2);

                if (inside(cx, cy, x1, y1, x2, y2) && pickQty[i] < 99)
                    pickQty[i]++;
            }

            // BACK
            if (inside(cx, cy, BACK_X1, BACK_Y1, BACK_X2, BACK_Y2))
                break;

            // CONFIRM ORDER
            if (inside(cx, cy, OK_X1, OK_Y1, OK_X2, OK_Y2))
            {
                if (pickedCount() == 0)
                {
                    msgTimer = 100;
                }
                else
                {
                    for (int i = 0; i < MENU_ITEM_COUNT; i++)
                        menuQty[i] = pickQty[i];

                    confirmed = true;
                    runConfirmPage();
                    break;
                }
            }
        }

        // ---------------- keyboard ----------------
        if (kbhit())
        {
            int key = getch();

            if (key == 27)
                break;
        }

        delay(20);
    }

    clearmouseclick(WM_LBUTTONDOWN);

    while (kbhit())
        getch();

    return confirmed;
}
