#include <graphics.h>
#include <conio.h>
#include <cmath>
#include <cstdio>

#include "../graphics/graphics_common.h"
#include "ui_common.h"
#include "menu_order.h"
#include "order_board.h"
#include "billing.h"

// ---------------- bill of the current order ----------------

static int billSubtotal = 0;
static int billVat = 0;
static int billTotal = 0;

static int payMethod = 0;                // 0 cash, 1 card, 2 mobile banking
static bool paid = false;

static int ordersCompleted = 0;          // statistics
static int totalEarned = 0;

static const char* methodName[3] = { "Cash", "Card", "Mobile Banking" };

static void calculateBill()
{
    billSubtotal = 0;

    for (int i = 0; i < MENU_ITEM_COUNT; i++)
        billSubtotal = billSubtotal + boardQty[i] * getMenuItemPrice(i);

    billVat = billSubtotal * 5 / 100;            // 5% VAT
    billTotal = billSubtotal + billVat;
}

// buttons
#define METHOD_Y1 536
#define METHOD_Y2 580

static int methodX1(int m) { return 255 + m * 168; }
static int methodX2(int m) { return 255 + m * 168 + 156; }

#define PAY_X1 350
#define PAY_Y1 606
#define PAY_X2 650
#define PAY_Y2 676

// ---------------- 5.11 BILL PAGE ----------------

static void drawBillPage(int mx, int my, bool paying, int progress)
{
    uiRect(0, 0, 1000, 700, COLOR(250, 238, 215));

    uiRect(0, 0, 1000, 62, COLOR(70, 38, 28));
    uiRect(0, 62, 1000, 67, COLOR(235, 175, 75));
    uiCenter(500, 30, "BILL & PAYMENT", 4, COLOR(255, 205, 100), COLOR(70, 38, 28));

    // receipt
    uiBox(250, 82, 750, 520, COLOR(255, 255, 255), COLOR(125, 75, 48), 3);
    uiCenter(500, 104, "CookScape Restaurant", 2, COLOR(205, 95, 30), COLOR(255, 255, 255));

    char head[80];
    sprintf(head, "Order #%d     Table %d", boardOrderNo, boardTable);
    uiCenter(500, 132, head, 1, COLOR(70, 38, 28), COLOR(255, 255, 255));

    // dashed line
    setcolor(COLOR(70, 38, 28));
    for (int x = 270; x < 730; x += 10)
        line(X(x), Y(150), X(x + 5), Y(150));

    uiText(275, 160, "Item", 1, COLOR(90, 60, 40), COLOR(255, 255, 255));
    uiText(440, 160, "Qty", 1, COLOR(90, 60, 40), COLOR(255, 255, 255));
    uiText(520, 160, "Price", 1, COLOR(90, 60, 40), COLOR(255, 255, 255));
    uiText(640, 160, "Amount", 1, COLOR(90, 60, 40), COLOR(255, 255, 255));

    int y = 186;

    for (int i = 0; i < MENU_ITEM_COUNT; i++)
    {
        if (boardQty[i] == 0)
            continue;

        char qty[20], price[20], amount[30];

        sprintf(qty, "%d", boardQty[i]);
        sprintf(price, "%d", getMenuItemPrice(i));
        sprintf(amount, "Tk %d", boardQty[i] * getMenuItemPrice(i));

        uiText(275, y, getMenuItemName(i), 2, COLOR(70, 38, 28), COLOR(255, 255, 255));
        uiText(445, y, qty, 2, COLOR(70, 38, 28), COLOR(255, 255, 255));
        uiText(520, y, price, 2, COLOR(70, 38, 28), COLOR(255, 255, 255));
        uiText(640, y, amount, 2, COLOR(70, 38, 28), COLOR(255, 255, 255));

        y = y + 32;
    }

    for (int x = 270; x < 730; x += 10)
        line(X(x), Y(386), X(x + 5), Y(386));

    char sub[40], vat[40], total[40];

    sprintf(sub, "Tk %d", billSubtotal);
    sprintf(vat, "Tk %d", billVat);
    sprintf(total, "Tk %d", billTotal);

    uiText(275, 398, "Subtotal", 2, COLOR(70, 38, 28), COLOR(255, 255, 255));
    uiText(640, 398, sub, 2, COLOR(70, 38, 28), COLOR(255, 255, 255));
    uiText(275, 426, "VAT (5%)", 2, COLOR(70, 38, 28), COLOR(255, 255, 255));
    uiText(640, 426, vat, 2, COLOR(70, 38, 28), COLOR(255, 255, 255));

    for (int x = 270; x < 730; x += 10)
        line(X(x), Y(456), X(x + 5), Y(456));

    uiText(275, 470, "TOTAL", 3, COLOR(205, 95, 30), COLOR(255, 255, 255));
    uiText(600, 470, total, 3, COLOR(205, 95, 30), COLOR(255, 255, 255));

    if (paying)
    {
        // simulated payment processing
        char text[80];
        sprintf(text, "Processing %s payment...", methodName[payMethod]);

        uiCenter(500, 556, text, 2, COLOR(40, 90, 170), COLOR(250, 238, 215));

        uiRect(300, 590, 700, 620, COLOR(220, 205, 185));
        uiRect(300, 590, 300 + 400 * progress / 100, 620, COLOR(60, 130, 210));
        uiOutline(300, 590, 700, 620, COLOR(70, 38, 28), 2);

        char pc[20];
        sprintf(pc, "%d%%", progress);
        uiCenter(500, 640, pc, 2, COLOR(70, 38, 28), COLOR(250, 238, 215));
    }
    else
    {
        for (int m = 0; m < 3; m++)
        {
            bool sel = (payMethod == m);
            bool hover = uiInside(mx, my, methodX1(m), METHOD_Y1, methodX2(m), METHOD_Y2);

            uiButton(methodX1(m), METHOD_Y1, methodX2(m), METHOD_Y2, methodName[m],
                     sel ? COLOR(60, 130, 210) : COLOR(140, 115, 90),
                     sel ? COLOR(80, 150, 230) : COLOR(170, 140, 110), hover, 1);
        }

        uiButton(PAY_X1, PAY_Y1, PAY_X2, PAY_Y2, "PAY NOW",
                 COLOR(50, 150, 70), COLOR(75, 180, 95),
                 uiInside(mx, my, PAY_X1, PAY_Y1, PAY_X2, PAY_Y2), 3);
    }
}

void runBilling()
{
    calculateBill();
    paid = false;
    payMethod = 0;

    bool paying = false;
    int progress = 0;

    uiFlush();

    while (true)
    {
        int mx = uiMouseX();
        int my = uiMouseY();

        uiBegin();
        drawBillPage(mx, my, paying, progress);
        uiEnd();

        if (paying)
        {
            progress = progress + 2;

            if (progress >= 100)
            {
                paid = true;
                ordersCompleted++;
                totalEarned = totalEarned + billTotal;
                break;
            }
        }
        else
        {
            int cx, cy;

            while (uiGetClick(&cx, &cy))
            {
                for (int m = 0; m < 3; m++)
                    if (uiInside(cx, cy, methodX1(m), METHOD_Y1, methodX2(m), METHOD_Y2))
                        payMethod = m;

                if (uiInside(cx, cy, PAY_X1, PAY_Y1, PAY_X2, PAY_Y2))
                    paying = true;
            }

            if (kbhit())
            {
                int key = getch();

                if (key == 13)
                    paying = true;
            }
        }

        delay(25);
    }

    uiFlush();
}

// ---------------- 5.12 ORDER COMPLETION PAGE ----------------

#define CONT_X1 250
#define CONT_Y1 612
#define CONT_X2 490
#define CONT_Y2 676

#define EXIT_X1 510
#define EXIT_Y1 612
#define EXIT_X2 750
#define EXIT_Y2 676

static void drawCompletePage(int mx, int my, int frame)
{
    uiRect(0, 0, 1000, 700, COLOR(232, 245, 233));

    // green circle with a tick that grows
    float grow = frame / 30.0f;

    if (grow > 1.0f)
        grow = 1.0f;

    setcolor(COLOR(27, 94, 32));
    setfillstyle(SOLID_FILL, COLOR(60, 160, 70));
    fillellipse(X(500), Y(88), uiUnit(46), uiUnit(46));

    int ax = X(500) - (int)(uiUnit(24) * grow);
    int ay = Y(88);
    int bx = X(500) - (int)(uiUnit(8) * grow);
    int by = Y(88) + (int)(uiUnit(18) * grow);
    int ex = X(500) + (int)(uiUnit(26) * grow);
    int ey = Y(88) - (int)(uiUnit(18) * grow);

    setcolor(COLOR(255, 255, 255));
    setlinestyle(SOLID_LINE, 0, 6);
    line(ax, ay, bx, by);
    line(bx, by, ex, ey);
    setlinestyle(SOLID_LINE, 0, 1);

    uiCenter(500, 160, "ORDER COMPLETE", 5, COLOR(27, 94, 32), COLOR(232, 245, 233));

    // summary
    uiBox(260, 200, 740, 590, COLOR(255, 255, 255), COLOR(60, 150, 70), 3);

    char line1[100];

    sprintf(line1, "Order #%d      Table %d", boardOrderNo, boardTable);
    uiText(285, 215, line1, 2, COLOR(70, 38, 28), COLOR(255, 255, 255));

    int y = 252;

    for (int i = 0; i < MENU_ITEM_COUNT; i++)
    {
        if (boardQty[i] == 0)
            continue;

        char it[80];
        char am[30];

        sprintf(it, "%s x%d", getMenuItemName(i), boardQty[i]);
        sprintf(am, "Tk %d", boardQty[i] * getMenuItemPrice(i));

        uiText(285, y, it, 2, COLOR(70, 38, 28), COLOR(255, 255, 255));
        uiText(620, y, am, 2, COLOR(70, 38, 28), COLOR(255, 255, 255));

        y = y + 28;
    }

    // totals at the bottom of the card
    char t1[60];

    sprintf(t1, "Total bill:  Tk %d", billTotal);
    uiText(285, 440, t1, 3, COLOR(205, 95, 30), COLOR(255, 255, 255));

    uiText(285, 482, "Payment status:", 2, COLOR(70, 38, 28), COLOR(255, 255, 255));
    uiText(520, 482, paid ? "PAID" : "UNPAID", 2,
           paid ? COLOR(30, 130, 50) : COLOR(200, 50, 40), COLOR(255, 255, 255));

    char t2[80];

    sprintf(t2, "Payment method: %s", methodName[payMethod]);
    uiText(285, 512, t2, 1, COLOR(70, 38, 28), COLOR(255, 255, 255));

    char t3[100];

    sprintf(t3, "Orders completed: %d     Total earned: Tk %d", ordersCompleted, totalEarned);
    uiText(285, 545, t3, 1, COLOR(70, 38, 28), COLOR(255, 255, 255));

    uiButton(CONT_X1, CONT_Y1, CONT_X2, CONT_Y2, "CONTINUE",
             COLOR(50, 150, 70), COLOR(75, 180, 95),
             uiInside(mx, my, CONT_X1, CONT_Y1, CONT_X2, CONT_Y2), 3);

    uiButton(EXIT_X1, EXIT_Y1, EXIT_X2, EXIT_Y2, "EXIT",
             COLOR(190, 60, 55), COLOR(220, 85, 80),
             uiInside(mx, my, EXIT_X1, EXIT_Y1, EXIT_X2, EXIT_Y2), 3);
}

bool runOrderComplete()
{
    int frame = 0;
    bool goOn = true;

    uiFlush();

    while (true)
    {
        int mx = uiMouseX();
        int my = uiMouseY();

        uiBegin();
        drawCompletePage(mx, my, frame);
        uiEnd();

        int cx, cy;

        bool decided = false;

        while (uiGetClick(&cx, &cy))
        {
            if (uiInside(cx, cy, CONT_X1, CONT_Y1, CONT_X2, CONT_Y2))
            {
                // CONTINUE leaves the completed restaurant session.
                goOn = false;
                decided = true;
            }

            if (uiInside(cx, cy, EXIT_X1, EXIT_Y1, EXIT_X2, EXIT_Y2))
            {
                goOn = false;
                decided = true;
            }
        }

        if (kbhit())
        {
            int key = getch();

            if (key == 13)
            {
                goOn = false;
                decided = true;
            }

            if (key == 27)
            {
                goOn = false;
                decided = true;
            }
        }

        if (decided)
            break;

        frame++;
        delay(25);
    }

    uiFlush();
    return goOn;
}
