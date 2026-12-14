#include <iostream>
#include <algorithm>
#include "triangle.h"
#include "display.h"


// void draw_filled_triangle(int x0, int y0, int x1, int y1, int x2, int y2, uint32_t color) {
//     //first sorting the triangles on height, (y0 < y1 < y2)
//     if (y0 > y1) {
//         std::swap(y0,y1);
//         std::swap(x0,x1);
//     }
//     if (y1 > y2) {
//         std::swap(y1,y2);
//         std::swap(x1,x2);
//     }
//     if (y0 > y1) {
//         std::swap(y0,y1);
//         std::swap(x0,x1);
//     }

//     TriangleEdge LongerEdge(x0,y0,x2,y2);     
//     TriangleEdge ShortEdgeA(x0,y0,x1,y1);
//     TriangleEdge ShortEdgeB(x1,y1,x2,y2);    

//     int xStart = x0;
//     int xEnd   = x0;

//      for(int y_inc = 0 ; y_inc <= (y2 - y0); y_inc++) { 

//         if(y_inc < ShortEdgeA.dy){
//             ShortEdgeA.EdgeInc(xStart, y_inc, color);

//         } else {
//             ShortEdgeB.EdgeInc(xStart, y_inc - ShortEdgeA.dy, color);
//         }

//         LongerEdge.EdgeInc(xEnd  , y_inc, color);

//         draw_line(xStart,y0 + y_inc,xEnd,y0 + y_inc,1,color);      
//     }        
// }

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

    int dy = (y2-y0);
    int mid_error = (x1 - x0)*dy - (y1 - y0)*(x2-x0);
    int quotient  = abs(mid_error / dy);
    int remainder = abs(mid_error % dy);

    if(2*remainder > dy) {
        quotient += 1;
    }

    int midx = (mid_error > 0)? midx = x1 -quotient : x1 + quotient ;
    draw_pixel(midx, y1,1,col_select(50,255,50,255));    

    draw_line(x0,y0,midx,y1,1,col_select(50,100,50,255));
    // draw_line(x0,y0,x2,y2,1,col_select(50,100,50,255));

    std::cout << "quotient = " << quotient << " Remainder=" << remainder << std::endl;    
    
    TriangleEdge LongerEdge(x0,y0,x2,y2);     
    TriangleEdge ShortEdgeA(x0,y0,x1,y1);
    TriangleEdge ShortEdgeB(x1,y1,x2,y2);    

    int xStart = x0;
    int xEnd   = x0;

    //  for(int y_inc = 0 ; y_inc <= (y2 - y0); y_inc++) { 

    //     if(y_inc < ShortEdgeA.dy){
    //         ShortEdgeA.EdgeInc(xStart, y_inc, color);

    //     } else {
    //         ShortEdgeB.EdgeInc(xStart, y_inc - ShortEdgeA.dy, color);
    //     }

    //     LongerEdge.EdgeInc(xEnd  , y_inc, color);

    //     draw_line(xStart,y0 + y_inc,xEnd,y0 + y_inc,1,color);      
    // }        
}


TriangleEdge::TriangleEdge(int32_t xStart, int32_t yStart, int32_t xEnd, int32_t yEnd){
    x0=(xStart);
    y0=(yStart);
    dx =(abs(xEnd - xStart));
    dy =(abs(yEnd - yStart));
    error = (dy>dx) ? -dy : dx;
    high =(dx>=dy) ?  1  : 0;
    yinv = (yStart>yEnd)  ? -1  : 1; 
    xinv = (xStart>xEnd)  ? -1  : 1;
    tie= (xinv>0 && high) || (yinv<0 && !high) ? 0 : 1;
    x_inc=(0);
}

void TriangleEdge::EdgeInc(int &xOut, int y_inc, uint32_t color) {
    if (y_inc > dy || y_inc < 0)
        return;     

    while (error >= tie && x_inc <= dx) {

        if (high) {
            draw_pixel(x0 + (x_inc)*xinv ,y0+(y_inc) * yinv ,1,color);
            xOut =x0 + (x_inc) * xinv;
        }
        error -= 2 * dy;
        x_inc++;
    }

    error += 2 * dx;

    if (!high) {
        xOut = x0 + (x_inc)*xinv;
    }
  
}
