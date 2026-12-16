#include <iostream>
#include <algorithm>
#include "triangle.h"
#include "display.h"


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
    
    int dy        = (y2-y0);
    int mid_error = (x1 - x0)*dy - (y1 - y0)*(x2-x0);

      //----------------------------------------------------//
     //Some Code for Finding the MidPoint on the LongEdge  //
    //====================================================//
    // int quotient  = abs(mid_error / dy);
    // int remainder = abs(mid_error % dy);
    
    // if(2*remainder >= dy) {
    //     quotient += 1;
    // }
    
    // int midx = (mid_error > 0)? midx = x1 -quotient : x1 + quotient ;
    
    // if(mid_error < 0)
    // {
    //     std::cout << "Left Side " << std::endl;
    // } else if(mid_error > 0) {
    //     std::cout << "Right Side " << std::endl;
    // }

    // if(mid_error == 0) {
    //     std::cout << "Mid " << std::endl;
    // }

    // draw_pixel(midx, y1,1,col_select(50,255,50,255));    
 
    
    TriangleEdge LongerEdge(x0,y0,x2,y2);     
    TriangleEdge ShortEdgeA(x0,y0,x1,y1,true);
    TriangleEdge ShortEdgeB(x1,y1,x2,y2,true); 

    if(mid_error < 0){
        ShortEdgeA.bMin = true;
        ShortEdgeB.bMin = true;
        LongerEdge.bMin = false;
    } else {
        ShortEdgeA.bMin = false;
        ShortEdgeB.bMin = false;
        LongerEdge.bMin = true;
    }

    int xStart = x0;
    int xEnd   = x0;

    for(int y_inc = 0 ; y_inc <=  dy ; y_inc++) { 
        if(y_inc < ShortEdgeA.dy) {
            ShortEdgeA.EdgeInc(xStart, y_inc, color);

        } else if(y_inc == ShortEdgeA.dy) {
            int tempx = xStart;
            
            ShortEdgeA.EdgeInc(xStart, y_inc,                 color);
            ShortEdgeB.EdgeInc(tempx , y_inc - ShortEdgeA.dy, color);

            if(ShortEdgeA.bMin) {
                xStart = std::min(tempx ,xStart );

            } else  {
                xStart = std::max(tempx ,xStart );
             
            }
        } else if( y_inc > ShortEdgeA.dy ) {
            ShortEdgeB.EdgeInc(xStart, y_inc - ShortEdgeA.dy, color);
            
        }

        LongerEdge.EdgeInc(xEnd  , y_inc, color);
        draw_line(xStart  ,y0 + y_inc ,xEnd, y0 + y_inc,1,color);   
        // draw_pixel(xStart ,y0 + y_inc, 1, col_select(255,255,0,255));
        // draw_pixel(xEnd   ,y0 + y_inc, 1, col_select(255,255,0,255));
        
    }        
}

TriangleEdge::TriangleEdge(int32_t xStart, int32_t yStart, int32_t xEnd, int32_t yEnd, bool bShort){
    x0    = (xStart);
    y0    = (yStart);
    dx    = (abs(xEnd - xStart));
    dy    = (abs(yEnd - yStart));
    error = (dy>dx)  ? -dy : dx;
    high  = (dx>=dy) ?  1  : 0;
    yinv  = (yStart>yEnd)  ? -1  : 1; 
    xinv  = (xStart>xEnd)  ? -1  : 1;
    tie   = (xinv>0 && high) || (yinv<0 && !high) ? 0 : 1;
    x_inc = 0;
    y_inc = 0;
    bShortEdge = (bShort);
}

void TriangleEdge::EdgeInc(int &xOut, int y_inc, uint32_t color) {
    if (y_inc > dy || y_inc < 0)
        return;     
      
    if(high) {
        xOut = x0 + (x_inc) * xinv;
    }

    while (error >= tie && x_inc <= dx) {
        error -= 2 * dy;
        x_inc++;
    }

    error += 2*dx;

    if (high) {
        if(bMin) {
            xOut = std::min(xOut,x0 + (x_inc-1) * xinv);
        } else  {
            xOut = std::max(xOut,x0 + (x_inc-1) * xinv);
        }
    } else {
        xOut = x0 + (x_inc)*xinv;
    } 
}

void TriangleEdge::PixelFlip(int mid_error) {
    if(bShortEdge) {
        if(mid_error <= 0){
            bMin = true;
        } else {
            bMin = false;
        }
    }

    if(!bShortEdge) {
        if(mid_error <= 0) {
            bMin = false;
        } else {
            bMin = true;
        }
    }
}


