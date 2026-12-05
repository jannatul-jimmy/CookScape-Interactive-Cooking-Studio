#ifndef UI_COMMON_H
#define UI_COMMON_H

// Small drawing helpers shared by the module pages
// (kitchen, billing ...).  All positions use the 1000 x 700 screen like X(), Y().

// ---- page flipping (double buffer) ----
void uiBegin();     // start drawing a new picture
void uiEnd();       // show the picture

// ---- drawing ----
int  uiUnit(int v);                                    // size that keeps circles round
void uiRect(int x1, int y1, int x2, int y2, int color);
void uiBox(int x1, int y1, int x2, int y2, int fill, int border, int thick);
void uiOutline(int x1, int y1, int x2, int y2, int color, int thick);
void uiText(int x, int y, const char* msg, int size, int color, int bk);     // left, top
void uiCenter(int x, int y, const char* msg, int size, int color, int bk);   // centred
void uiOval(int cx, int cy, int dx, int dy, int rx, int ry, int color);      // round units
void uiBarU(int cx, int cy, int dx1, int dy1, int dx2, int dy2, int color);
void uiLineU(int cx, int cy, int dx1, int dy1, int dx2, int dy2, int color, int thick);
void uiButton(int x1, int y1, int x2, int y2, const char* label,
              int color, int hoverColor, bool hover, int size);

// ---- mouse / keyboard ----
bool uiInside(int mx, int my, int x1, int y1, int x2, int y2);
int  uiMouseX();                          // 0..1000
int  uiMouseY();                          // 0..700
bool uiGetClick(int* x, int* y);          // true = a click was waiting
void uiFlush();                           // throw away old clicks and keys

#endif
