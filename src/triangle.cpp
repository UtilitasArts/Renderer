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

    // vec3_t LongEdge = vec3_t(x2,y2,0) - vec3_t(x0,y0,0);
    // vec3_t  MidEdge = vec3_t(x1,y1,0) - vec3_t(x0,y0,0);
    // vec3_t Cross = cross(MidEdge,LongEdge);

    // if(y0 == y1) {
    //     if(x0 < x1) {
    //         std::swap(y0,y1);
    //         std::swap(x0,x1);

    //     }
    // }

    // if(y1 == y2) {
    //     if(x1 > x2) {
    //         std::swap(y2,y1);
    //         std::swap(x2,x1);

    //     }
    // }
    
    const int dy        = (y2-y0);
    const int mid_error = (x1 - x0)*dy - (y1 - y0)*(x2-x0);

    TriangleEdge LongerEdge(x0,y0,x2,y2);     
    TriangleEdge ShortEdgeA(x0,y0,x1,y1);
    TriangleEdge ShortEdgeB(x1,y1,x2,y2); 

    if(mid_error < 0){
        ShortEdgeA.bMin = true;
        ShortEdgeB.bMin = true;
        LongerEdge.bMin = false;

    } else {
        ShortEdgeA.bMin = false;
        ShortEdgeB.bMin = false;
        LongerEdge.bMin = true;

    }

    int xStart    = x0;
    int xEnd      = x0;

    int xStartMin = x0;
    int xStartMax = x0;

    int xEndMin   = x0;
    int xEndMax   = x0;

    for(int y_inc = 0 ; y_inc <=  dy ; y_inc++) { 
        if(y_inc < ShortEdgeA.dy) {
            xStart = ShortEdgeA.EdgeInc();

            xStartMin = ShortEdgeA.xMin;
            xStartMax = ShortEdgeA.xMax;

        }
        else if(y_inc == ShortEdgeA.dy) {
            int xStartA = ShortEdgeA.EdgeInc();
            int xStartB = ShortEdgeB.EdgeInc();    
            
            xStart = (ShortEdgeA.bMin) ? std::min(xStartA, xStartB) : std::max(xStartA, xStartB);

            xStartMin =  std::min(ShortEdgeA.xMin, ShortEdgeB.xMin);
            xStartMax =  std::max(ShortEdgeA.xMax, ShortEdgeB.xMax);
            
        } else {
            xStart = ShortEdgeB.EdgeInc();  

            xStartMin = ShortEdgeB.xMin;
            xStartMax = ShortEdgeB.xMax;
        }
        
        xEnd = LongerEdge.EdgeInc();

        xEndMin   = LongerEdge.xMin;
        xEndMax   = LongerEdge.xMax;

        if(xStart > xEnd){
            std::swap(xStart,xEnd);
        }

        for(int i = xStart; i <= xEnd; i++) {

            // if(i >= min_Edge || (y1 == y2 && y_inc == dy)) continue;
            // if(i >= xStartMin && i <= xStartMax) continue;

            // if(y_inc == dy && y1 == y2) continue;

            draw_pixel(i,y0 + y_inc, 1 ,col_select(100,100,100,255));
        }

            draw_pixel(xEndMin,y0+y_inc,1,col_select(255,0,0,255));
            draw_pixel(xEndMax,y0+y_inc,1,col_select(255,0,0,255));
        
    }        
}

TriangleEdge::TriangleEdge(int32_t xStart, int32_t yStart, int32_t xEnd, int32_t yEnd) :
    x0(xStart),
    y0(yStart),
    dx(abs(xEnd - xStart)),
    dy(abs(yEnd - yStart)),
    error((dy>dx)  ? -dy : dx),
    high((dx>=dy) ?  1  : 0),
    yinv((yStart>yEnd)  ? -1  : 1), 
    xinv( (xStart>xEnd)  ? -1  : 1),
    tie((xinv>0 && high) || (yinv<0 && !high) ? 0 : 1),
    x_inc(0),
    y_inc(0) {}

int TriangleEdge::EdgeInc() {     
     
    int x = x0 + (x_inc) * xinv;
    
    while (error >= tie && x_inc <= dx) {
        error -= 2 * dy;
        x_inc++;
    }

    error += 2*dx;

    if (high) {
        xMin = std::min(x,x0 + (x_inc-1) * xinv);
        xMax = std::max(x,x0 + (x_inc-1) * xinv);

        if(bMin) {
            x = xMin;
        } else  {
            x = xMax;
        }

    } else {
        x = x0 + (x_inc)*xinv;

        xMin = x;
        xMax = x;
    } 

    if(xMin > xMax) {
        std::swap(xMin,xMax);
    }

    return x;
}


