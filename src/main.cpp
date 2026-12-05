
#include <graphics.h>
#include <conio.h>
#include <cstring>

#include "graphics/graphics_common.h"
#include "graphics/home_graphics.h"
#include "graphics/exterior_graphics.h"
#include "graphics/interior_graphics.h"

// =====================================================
// SCREEN VARIABLES
// =====================================================

int screenW, screenH;

// =====================================================
// COORDINATE FUNCTIONS
// =====================================================

int X(int x)
{
    return x * screenW / 1000;
}

int Y(int y)
{
    return y * screenH / 700;
}

int RX(int r)
{
    return r * screenW / 1000;
}

int RY(int r)
{
    return r * screenH / 700;
}

// =====================================================
// TEXT FUNCTION
// =====================================================

void drawText(int x, int y, const char* msg,
              int size, int color)
{
    char text[100];
    strcpy(text, msg);

    setcolor(color);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, size);
    settextjustify(CENTER_TEXT, CENTER_TEXT);

    outtextxy(X(x), Y(y), text);

    settextjustify(LEFT_TEXT, TOP_TEXT);
}

// =====================================================
// HOME PAGE DISPLAY
// =====================================================

void showHomePage(bool hoverStart, bool hoverExit)
{
    setactivepage(0);

    drawHomeScreen(hoverStart, hoverExit);

    setvisualpage(0);
}

// =====================================================
// MAIN FUNCTION
// =====================================================

int main()
{
    // Screen dimensions
    screenW = getmaxwidth();
    screenH = getmaxheight();

    // Initialize fullscreen window
    // Double buffering enabled
    initwindow(
        screenW,
        screenH,
        "CookScape - Interactive Restaurant",
        0,
        0,
        true,
        true
    );

    // Initial graphics page
    setactivepage(0);
    setvisualpage(0);

    bool hoverStart = false;
    bool hoverExit = false;

    // Display Home Page
    showHomePage(false, false);

    // =================================================
    // HOME PAGE LOOP
    // =================================================

    while (true)
    {
        // Get current mouse position
        int mx = mousex() * 1000 / screenW;
        int my = mousey() * 700 / screenH;

        // Start button hover detection
        bool newHoverStart =
            (mx >= 310 && mx <= 690 &&
             my >= 330 && my <= 405);

        // Exit button hover detection
        bool newHoverExit =
            (mx >= 310 && mx <= 690 &&
             my >= 435 && my <= 510);

        // Update Home Page only when hover changes
        if (newHoverStart != hoverStart ||
            newHoverExit != hoverExit)
        {
            hoverStart = newHoverStart;
            hoverExit = newHoverExit;

            showHomePage(hoverStart, hoverExit);
        }

        // =================================================
        // MOUSE CLICK HANDLING
        // =================================================

        if (ismouseclick(WM_LBUTTONDOWN))
        {
            int cx, cy;

            getmouseclick(WM_LBUTTONDOWN, cx, cy);

            // Convert screen coordinates
            // to 1000 x 700 reference coordinates
            cx = cx * 1000 / screenW;
            cy = cy * 700 / screenH;

            // ---------------------------------------------
            // EXIT BUTTON
            // ---------------------------------------------

            if (cx >= 310 && cx <= 690 &&
                cy >= 435 && cy <= 510)
            {
                break;
            }

            // ---------------------------------------------
            // START RESTAURANT BUTTON
            // ---------------------------------------------

            if (cx >= 310 && cx <= 690 &&
                cy >= 330 && cy <= 405)
            {
                // -----------------------------------------
                // 1. CUSTOMER ENTRY ANIMATION
                // -----------------------------------------

                runExteriorScene();

                // -----------------------------------------
                // 2. RESTAURANT INTERIOR
                //    Customer seating
                //    Waiter approaches
                //    Waiter places tablet
                //    Customers view menu
                // -----------------------------------------

                runRestaurantInterior();

                // -----------------------------------------
                // 3. RESTORE HOME PAGE
                // -----------------------------------------

                hoverStart = false;
                hoverExit = false;

                setactivepage(0);

                showHomePage(false, false);
            }
        }

        // =================================================
        // ESCAPE KEY
        // =================================================

        if (kbhit())
        {
            int key = getch();

            if (key == 27)
            {
                break;
            }
        }

        delay(20);
    }

    // =================================================
    // CLOSE APPLICATION
    // =================================================

    closegraph();

    return 0;
}
