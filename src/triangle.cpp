#include <iostream>
#include "triangle.h"

void draw_filled_triangle(int x0, int y0, int x1, int y1, int x2, int y2, uint32_t color) {
    //first sorting the triangles on height, (y0 < y1 < y2)
    if (y0 > y1) {
        std::swap(y0,y1);
        std::swap(x0,x1);
    }
    if (y1 > y2) {
        std::swap(y1,y2);
        std::swap(x1,x2);
    }
    if (y0 > y1) {
        std::swap(y0,y1);
        std::swap(x0,x1);
    } 

    

    

}
