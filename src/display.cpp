#include "display.h"
#include <iostream>
#include <cmath>
#include <algorithm>

Cull_Method cull_method     = CULL_BACKFACE;
Render_Method render_method = RENDER_WIRE;
Line_Method line_method = RENDER_CURRENT_LINE;

SDL_Window*   window              = NULL;
SDL_Renderer* renderer            = NULL;
uint32_t*    frame_buffer         = NULL;
SDL_Texture* frame_buffer_texture = NULL;

uint32_t window_width  = 256;
uint32_t window_height = 144;

bool InitializeWindow(void)  {    
    if (!SDL_Init(SDL_INIT_VIDEO)){
        fprintf(stderr,"Unable to initialize SDL\n");
        return false;
    }

    const SDL_DisplayMode* display_mode = SDL_GetCurrentDisplayMode(1);
    // window_width  = display_mode->w ;
    // window_height = display_mode->h;

    //create a window
    window = SDL_CreateWindow("Renderer", window_width, window_height,0);
    if(!window){ 
    fprintf(stderr,"Error Creating Window"); 
    return false;
    }   

    SDL_SetWindowFullscreen(window,true);

    //Create SDL renderer
    renderer = SDL_CreateRenderer(window, NULL);        
    if(!renderer){
        fprintf(stderr,"Error Creating Renderer\n");
        return false;
    } 
    return true; 
}

void DestroyWindow(void) {
    delete(frame_buffer);
    SDL_DestroyTexture(frame_buffer_texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void clear_frame_buffer(uint32_t color) {
    for(int y = 0; y < window_height;y++){
        for(int x = 0; x < window_width; x++) {

            frame_buffer[ (window_width*y) + x] = color;            
        }
    }
}

void render_frame_buffer(void) {
    SDL_UpdateTexture(frame_buffer_texture,NULL,frame_buffer,(int)window_width * sizeof(uint32_t));
    SDL_RenderTexture(renderer,frame_buffer_texture,NULL,NULL);
}

bool mod_dist(int32_t center, int32_t dist, int32_t x) {      
    int32_t half_point = center/2;
    int32_t distance = half_point - std::abs(half_point - x %center);     
    return (distance < dist);       
}

uint32_t col_select(uint32_t red, uint32_t green, uint32_t blue, uint32_t alpha) {
    uint32_t color = blue+green*256+red*256*256+alpha*256*256*256;
    return color;    
}

void draw_dots() {
    int32_t value = 100;   
    int32_t cell_width = 10;
    int32_t centerx = window_width>>1;

    for(int x = cell_width; x <= centerx; x+= cell_width){ 
        for(int y = cell_width; y < window_height; y+= cell_width){        
            draw_pixel(x                     , y,1,col_select(value,value,value,255));
            draw_pixel(centerx + x-cell_width, y,1,col_select(value,value,value,255));                       
        }  
    }      
}

  //----------------//
 // Drawing Pixels //
//================//
void draw_pixel(int32_t x, int32_t y, int32_t r, uint32_t color) {   
    if(r > 1)
    {
        for(int i = -r; i < r; i++){    
            int jmax = sqrt(r*r - i*i );   
            for(int j = -jmax; j < jmax; j++){            
                uint32_t curx = i + x ;
                uint32_t cury = j + y ;  

                if((window_width*cury) + curx <= window_width * window_height)
                {
                    frame_buffer[ (window_width*cury) + curx] = color;  
                }            
            }      
        } 
    }
    else 
    {
        if(x >= 0 && x < window_width && y >= 0 &&  y < window_height ){
            frame_buffer[(window_width*y) + x] = color;
        } 
    }   
}

  //---------------------------//
 // Bresenam's Line Algorithm //
//===========================//
void draw_line_low_angle(int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t r, uint32_t color){
    if (x0 > x1) {
        std::swap(x0, x1);
        std::swap(y0, y1);
    }  
    int dx = x1-x0;
    int dy = y1-y0;    
    
    int yi = 1;
    if(dy < 0) {
        yi  = -1;
        dy *= -1;
    }

    int D  = (2*dy) - dx;
    int y  = y0;

    for(int x = x0; x <= x1 ;x++){
        draw_pixel(x, y, r, color);
        if (D > 0){
            y = y + yi;
            D += 2*(dy-dx);
        } else {
            D += 2*dy;
        }
    }
}

void draw_line_high_angle(int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t r, uint32_t color){
    if (y0 > y1) {
        std::swap(x0, x1);
        std::swap(y0, y1);
    }

    int dx = x1-x0;
    int dy = y1-y0;

    int xi = 1;
    if(dx < 0) {
        xi  = -1;
        dx *= -1;
    }

    int D  = (2*dx) - dy;
    int x  = x0;

    for(int y = y0; y <= y1 ;y++){        
        draw_pixel(x, y, r, color);
        if (D > 0){
            x = x + xi;
            D += 2*(dx-dy);
        } else {
            D += 2*dx;
        }
    }
}

// void draw_line(int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t r, uint32_t color){
//     if(abs(y1-y0) < abs(x1-x0)){
//         draw_line_low_angle(x0, y0, x1, y1,r,color);
//     } else {
//         draw_line_high_angle(x0, y0, x1, y1,r,color);
//     }    
// }

void draw_line(int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t r, uint32_t color){
    if(abs(y1-y0) < abs(x1-x0)){
        if (x0 > x1) {
            std::swap(x0, x1);
            std::swap(y0, y1);
        }
        int dx = x1-x0;
        int dy = y1-y0;    
        
        int i = 1;
        if(dy < 0) {
            i  = -1;
            dy *= -1;
        }

        int D  = 2*dy - dx;
        int y  = y0;

        for(int x = x0; x <= x1 ;x++){
            draw_pixel(x, y, r, color);
            if (D > 0){
                y = y + i;
                D += 2*(dy-dx);
            } else {
                D += 2*dy;
            }
        }
    } else {
        if (y0 > y1) {
            std::swap(x0, x1);
            std::swap(y0, y1);
        }

        int dx = x1-x0;
        int dy = y1-y0;

        int i = 1;
        if(dx < 0) {
            i  = -1;
            dx *= -1;
        }

        int D  = 2*dx - dy;
        int x  = x0;

        for(int y = y0; y <= y1 ;y++){        
            draw_pixel(x, y, r, color);
            if (D > 0){
                x = x + i;
                D += 2*(dx-dy);
            } else {
                D += 2*dx;
            }
        }
    }    
}

// void draw_fill_triangle(int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t r, uint32_t color) {
//     if (x0 > x1) {
//         std::swap(x0, x1);
//         std::swap(y0, y1);
//     }    
//     int dx = abs(x1 - x0);
//     int dy = abs(y1 - y0);

//     int i = 1;
//     if(y0 > y1) {
//         i  = -1;
//     }

//     int error = 0;

//     int error_margin = dx;
//     if (abs(dy)>abs(dx)) error_margin = dy;

//     int y_inc = 0;  
//     int x_inc = 0;

//     bool bdrawn = false;

//     for(int x = x0 ; x <= x1; x++) { 
//         while(abs(error + error_margin) > abs(error) && y_inc <= dy) {            
//             error -= dx;          
//             y_inc ++ ;
//             draw_pixel(x,y0 + (y_inc -1) * i ,1,color);  
//             bdrawn = true;
//         } 

//         if(!bdrawn) draw_pixel(x,y0 + (y_inc -1) * i ,1,color); 

//         error += dy;
//         bdrawn = false;
//     }    
// }


// void draw_fill_triangle(int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t r, uint32_t color) {
//     if (x0 > x1) {
//         std::swap(x0, x1);
//         std::swap(y0, y1);
//     }    
//     int dx = abs(x1 - x0);
//     int dy = abs(y1 - y0);

//     int i = (y0 > y1) ? -1 : 1; 

    

//     int error = 0;
//     int error_margin = dx;
//     if (abs(dy)>abs(dx)) error_margin = dy;    

//     int tie = (i>0 && abs(dx)>abs(dy) ) ? 0 : 1;

//     int y_inc = 0;      
//     bool bdraw = false;

//     for(int x = x0 ; x <= x1; x++) {             
//         while( ((i > 0 && abs(error + error_margin) - abs(error) >= 0)
//             ||  (i < 0 && abs(error + error_margin) - abs(error) >  0)) 
//             && y_inc <= dy ) {  
                
//                 draw_pixel(x,y0 + (y_inc) * i ,1,color); 
//                 error -= dx;          
//                 y_inc ++ ;
//                 bdraw = true;
//             }       
            
//         if(!bdraw) {
//             draw_pixel(x,y0 + (y_inc-1) * i ,1,color);
//         }

//         bdraw = false;
//         error += dy;
//     }    
// }

// void draw_line2(int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t r, uint32_t color) {
//     if (x0 > x1) {
//         std::swap(x0, x1);
//         std::swap(y0, y1);
//     }    
//     int dx = abs(x1 - x0);
//     int dy = abs(y1 - y0);
    
//     int error = 0;    
//     int error_margin = (dy>dx) ? dy : dx;     
//     int i   = (y0 > y1) ? -1 : 1; 
//     int tie = (i > 0 && error_margin == dy ) || (dx == 0 && dy == 0) ? 0 : 1;

//     int y_inc = 0;      
//     bool bdraw = false;

//     for(int x = x0 ; x <= x1; x++) {             
//         while( abs(error + error_margin) - abs(error) >= tie && y_inc <= dy ) {                  
//                 draw_pixel(x,y0 + (y_inc) * i ,1,color); 
//                 error -= dx;          
//                 y_inc ++ ;
//                 // bdraw = true;
//             }       
            
//         if(!bdraw) {
//             draw_pixel(x,y0 + (y_inc-1) * i ,1,color);
//         }

//         bdraw = false;
//         error += dy;
//     }    
// }

void draw_line2(int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t r, uint32_t color) {
    if (x0 > x1) {
        std::swap(x0, x1);
        std::swap(y0, y1);
    }    
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    
    int error = 0;    
    int error_margin = (dy>dx) ? dy : dx;   
    int i   = (y0 > y1) ? -1 : 1; 

    int tie = (i > 0 && error_margin == dy ) || (dx == 0 && dy == 0) ? 0 : 1;

    int y_inc = 0;      
    bool bdraw = false;
    int abs_error = 0;

    for(int x = x0 ; x <= x1; x++) {    
                 
        while( abs(error + error_margin) - abs(error)  >= tie  && y_inc <= dy ) { 

                draw_pixel(x,y0 + (y_inc) * i ,1,color); 
                error -= dx;        
                y_inc ++ ;

                // abs_error = abs(error);
                // bdraw = true;
            }       
            
        if(!bdraw) {
            draw_pixel(x,y0 + (y_inc-1) * i ,1,color);
        }
        
        bdraw = false;
        error += dy;
    }    
}











  //----------------//
 // Drawing Shapes //
//================//
void draw_triangle(triangle_t& triangle, int32_t r, uint32_t color){
    draw_line(triangle.points[0].x,
              triangle.points[0].y,
              triangle.points[1].x,
              triangle.points[1].y, r, color);

    draw_line(triangle.points[1].x,
              triangle.points[1].y,
              triangle.points[2].x,
              triangle.points[2].y, r,color);

    draw_line(triangle.points[2].x,
              triangle.points[2].y,
              triangle.points[0].x,
              triangle.points[0].y, r,color);   
}

void draw_triangle2(triangle_t& triangle, int32_t r, uint32_t color){
    draw_line2(triangle.points[0].x,
              triangle.points[0].y,
              triangle.points[1].x,
              triangle.points[1].y, r, color);

    draw_line2(triangle.points[1].x,
              triangle.points[1].y,
              triangle.points[2].x,
              triangle.points[2].y, r,color);

    draw_line2(triangle.points[2].x,
              triangle.points[2].y,
              triangle.points[0].x,
              triangle.points[0].y, r,color);   
}


void draw_triangle(int x0, int y0, int x1, int y1, int x2, int y2, int32_t r, uint32_t color){
    draw_line(x0,y0,x1,y1,r,color);
    draw_line(x1,y1,x2,y2,r,color);
    draw_line(x2,y2,x0,y0,r,color);
}


void draw_rect(uint32_t x, uint32_t y, uint32_t w, uint32_t h, uint32_t color) {
    for(uint32_t i = 0; i < w; i++) {
        for(uint32_t j = 0; j < h; j++) {
            uint32_t curx =  i + x - w/2;
            uint32_t cury =  j + y - h/2;
            draw_pixel(curx,cury,1,color);
        }
    }
}

void draw_circle(int32_t posx, int32_t posy, int32_t r, int32_t width)  {
    for(int y = 0; y < window_height;y++){
            for(int x = 0; x < window_width; x++){              

            int32_t xoffset = abs(x - posx);
            int32_t yoffset = abs(y - posy);          
            
            uint32_t disc = sqrt(xoffset*xoffset + yoffset*yoffset);         
            
            if(disc <= r && disc >= r-width)
                frame_buffer[ (window_width*y) + x] = col_select(2,255,255,255);                 
        }                
    }
}



