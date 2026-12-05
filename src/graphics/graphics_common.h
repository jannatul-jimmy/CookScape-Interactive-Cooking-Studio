#ifndef GRAPHICS_COMMON_H
#define GRAPHICS_COMMON_H

extern int screenW;
extern int screenH;

int X(int x);
int Y(int y);

int RX(int r);
int RY(int r);

void drawText(int x, int y, const char* msg,
              int size, int color);

#endif