#include <iostream>
#include "triangle.h"
#include "display.h"

struct TriangleEdge {
    TriangleEdge(int32_t x0, int32_t y0, int32_t x1, int32_t y1,bool bflip =false) :
    flip(bflip),
    x0(x0),
    y0(y0),
    dx(abs(x1 - x0)),
    dy(abs(y1 - y0)),
    error((dy>dx) ? -dy : dx),
    high((dx>=dy) ?  1  : 0),
    yinv((y0>y1)  ? -1  : 1), 
    xinv((x0>x1)  ? -1  : 1),
    tie((xinv>0 && high) || (yinv<0 && !high) ? 0 : 1),
    x_inc(0) {}

    inline void EdgeInc(int& xOut, int y_inc, uint32_t color) {
        if(y_inc > dy || y_inc < 0) return;

           if(high && flip){
                // draw_pixel(x0 + (x_inc-1)*xinv ,y0+(y_inc) * yinv ,1,color);
                xOut = x0 + (x_inc)*xinv;
            }
     
            while(error >= tie && x_inc <= dx) {
                error -= 2*dy;
                x_inc ++;
            }
            error += 2*dx;   
    
            if(high && !flip){
                // draw_pixel(x0 + (x_inc-1)*xinv ,y0+(y_inc) * yinv ,1,color);
                xOut = x0 + (x_inc-1)*xinv;
            }

            if(!high) {
                // draw_pixel(x0 + (x_inc  )*xinv ,y0 + (y_inc) * yinv ,1,color);
                xOut = x0 + (x_inc )*xinv;
            }   
    };

    const int    x0;
    const int    y0;
    const int    dx;
    const int    dy;
    const bool high;
    const int  yinv;
    const int  xinv;
    const int   tie;
    const  bool flip;
    
    int error;
    int x_inc;
};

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

    TriangleEdge ShortEdgeA(x0,y0,x1,y1);
    TriangleEdge ShortEdgeB(x1,y1,x2,y2);
    
    TriangleEdge LongerEdge(x0,y0,x2,y2);

    int xStart = x0;
    int xEnd   = x0;
    int yStart = y0;
    int yEnd   = y0;

     for(int y_inc = 0 ; y_inc <= (y2 - y0); y_inc++) { 

        ShortEdgeA.EdgeInc(xStart, y_inc, color);
        ShortEdgeB.EdgeInc(xStart, y_inc - ShortEdgeA.dy, color);
        LongerEdge.EdgeInc(xEnd  , y_inc, color);

        // draw_pixel(xStart ,yStart ,1,color);
        // draw_pixel(xEnd   ,yEnd ,1,color);

        draw_line(xStart,y0 + y_inc,xEnd,y0 + y_inc,1,color);
        // LongerEdge.EdgeInc(y_inc, color);
        


    }    
    
}


// void draw_line_vertically(int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t r, uint32_t color) {

//     TriangleEdge EdgeA(x0,y0,x1,y1);

//     for(int y_inc = 0 ; y_inc <= EdgeA.dy; y_inc++) { 
        
//         EdgeA.EdgeInc(y_inc,color);
        


//     }    
// }