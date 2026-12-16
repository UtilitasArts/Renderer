#pragma once
#include "vector.h"

struct face_t{
    int a;
    int b; 
    int c;
};

struct triangle_t {
    vec2_t points[3];
};

struct TriangleEdge {
    TriangleEdge(int32_t xStart, int32_t yStart, int32_t xEnd, int32_t yEnd, bool bShort = false);
   void EdgeInc(int &xOut, int y_inc, uint32_t color);
   void PixelFlip(int mid_error);

    int    y0;
    int    x0;
    int    y1;
    int    x1;
    int    dx;
    int    dy;
    bool high;
    int  yinv;
    int  xinv;
    int   tie;

    int error;
    int x_inc;
    int y_inc;

    bool bMin;
    bool bShortEdge;
};

void draw_filled_triangle(int x0, int y0, int x1, int y1, int x2, int y2, uint32_t color);

void draw_line_vertically(int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t r, uint32_t color);
