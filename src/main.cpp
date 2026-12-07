#include <stdio.h>
#include <iostream>
#include <SDL3/SDL.h>
#include <cmath>
#include <numbers>
#include <vector>

#include "timer.h"
#include "display.h"
#include "vector.h"
#include "mesh.h"
#include "triangle.h"

  //------------------//
 // Global Variables //
//==================//
Timer::TimeStepManager time_manager{60};
std::vector<triangle_t> triangles_to_render;
float angle = 0;

  //--------//
 // Camera //
//========//
vec3_t camera_position = {0,0,0};
float  fov_factor      = 640.f;

bool is_running = false;

  //-------//
 // Setup //
//=======//
void Setup(void) {    

    frame_buffer = new uint32_t[window_width * window_height];
    frame_buffer_texture = SDL_CreateTexture(renderer,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STREAMING,window_width,window_height);
    
    load_obj_file_data("RubberToyTriangulated");
    time_manager.Start();  
}

  //--------//
 // Inputs //
//========//
void ProcessInput(void) {
    SDL_Event event;
    SDL_PollEvent(&event);

    switch (event.type){
        case SDL_EVENT_QUIT:
        is_running = false;
        break;
        case SDL_EVENT_KEY_DOWN:
        if (event.key.key == SDLK_ESCAPE)
            is_running = false;         
        if (event.key.key == SDLK_1)
            render_method = RENDER_WIRE_VERTEX;
        if (event.key.key == SDLK_2)
            render_method = RENDER_WIRE;
        if (event.key.key == SDLK_3)
            render_method = RENDER_FILL_TRIANGLE;
        if (event.key.key == SDLK_4)
            render_method = RENDER_FILL_TRIANGLE_WIRE;
        if (event.key.key == SDLK_L)
            line_method = RENDER_OTHER_LINE;
        if (event.key.key == SDLK_K)
            line_method = RENDER_CURRENT_LINE;
        if (event.key.key == SDLK_C)
            cull_method   = CULL_BACKFACE;
        if (event.key.key == SDLK_D)
            cull_method   = CULL_NONE;
            break;
    }    
}

  //---------//
 // Project //
//=========//
vec2_t Project(vec3_t point ){
    vec2_t projected_point = { 
    .x= fov_factor * point.x / point.z,
    .y= fov_factor * point.y / point.z
    };


    return projected_point;
}

  //--------//
 // update //
//========//
void Update(void) {
    using namespace std::numbers; 
    triangles_to_render.resize(0);   

    // cube_rotation.x += (2*pi) / 10.0  * time_manager.fixed_dt;  
    mesh.rotation.y += (2*pi) / 10.0   * time_manager.fixed_dt; 

    

    angle += time_manager.fixed_dt / 2.f;
    // mesh.rotation.z += (2*pi) / 5.0   * time_manager.fixed_dt; 

      //--------------------------------------//
     // Loop over all the faces or our mesh  // 
    //======================================// 
    for(int32_t i = 0; i < mesh.faces.size(); i++){
        face_t cube_face = mesh.faces[i];
        
          //----------------------------------------------------------------------//
         // Each face has vertex id's, We use those Id's to grab the vertex data // 
        //======================================================================// 
        vec3_t face_vertices[3];
        face_vertices[0] = mesh.vertices[cube_face.a -1];
        face_vertices[1] = mesh.vertices[cube_face.b -1];
        face_vertices[2] = mesh.vertices[cube_face.c -1];

        triangle_t projected_triangle;  
        vec3_t  transformed_vertices[3];  

        for (int32_t j = 0; j < 3; j++){
              //--------------------//
             // Transform Vertices // 
            //====================// 
            vec3_t transformed_vertex = face_vertices[j];
            transformed_vertex        = vec_rotate(transformed_vertex,mesh.rotation);
            transformed_vertex.z     += 3;     

          //-------------------------------------------------------------------------------//
         // Loop over all the transformed vertices of our face and transform & project it // 
        //===============================================================================//             
              //------------------//
             // Project Vertices // 
            //==================//
            vec2_t projected_point = Project(transformed_vertex);  

              //-----------------------------------------------//
             // Translate Projected Vertices To Center Screen // 
            //===============================================//
            projected_point.x  += window_width/2;
            projected_point.y  += window_height/2;
            
            projected_triangle.points[j] = projected_point;            
        }             

          //------------------//
         // Backface Culling // 
        //==================//

        if(cull_method == CULL_BACKFACE) {
            const vec3_t vector_a   = from_vec2(projected_triangle.points[0]);
            const vec3_t vector_b   = from_vec2(projected_triangle.points[1]);
            const vec3_t vector_c   = from_vec2(projected_triangle.points[2]);

            const vec3_t vector_ab  = vector_b - vector_a;        
            const vec3_t vector_ac  = vector_c - vector_a;
            
            // normalize(vector_ab);
            // normalize(vector_ac);            
            // normalize(normal);  
            // vec3_t camera_ray = camera_position - vector_a;  
            // float dot_normal_camera = dot(camera_ray,normal);

            if(cross(vector_ab,vector_ac).z > 0) {
                continue;
            } 

        }

        triangles_to_render.push_back(projected_triangle);    
    }  
}

  //--------//
 // Render //
//========//
void Render(void) { 
   using namespace std::numbers; 
   clear_frame_buffer(0xFF000000);

   draw_dots();  
    uint32_t line_color = col_select(255,255,0,255);         
    uint32_t vert_color = col_select(255,255,255,255);           

//    for(int i = 0; i < triangles_to_render.size(); i++) {
//         triangle_t triangle = triangles_to_render[i];


//         if(render_method == RENDER_WIRE ||
//            render_method == RENDER_WIRE_VERTEX ||
//            render_method == RENDER_FILL_TRIANGLE_WIRE ) {

//             if(line_method == RENDER_CURRENT_LINE)
//             {
//                 draw_triangle(triangle, 1,  col_select(255,0,0,255));
//             }else
//             {
//                 draw_triangle2(triangle, 1, col_select(255,255,0,255));
//             }
//         }
//         if(render_method == RENDER_WIRE_VERTEX) {
//             draw_pixel(triangle.points[0].x,triangle.points[0].y,3,vert_color);
//             draw_pixel(triangle.points[1].x,triangle.points[1].y,3,vert_color);
//             draw_pixel(triangle.points[1].x,triangle.points[1].y,3,vert_color);        
//         }       
        
//     }  
    

    vec2_t v0 = {window_width/2,window_height/2};
    vec2_t v1 = {v0.x + sin(angle)*90,v0.y+cos(angle)*90};

    // // vec2_t v2 = {1,10};
    // // vec2_t v3 = {20,70};

    // // vec2_t v4 = {1,20};
    // // vec2_t v5 = {50,20};

    // // vec2_t v6 = {100,80};
    // // vec2_t v7 = {10,80};

    // // vec2_t v0 = {10,40};
    // // vec2_t v1 = {10,10};

    // // vec2_t v2 = {15,10};
    // // vec2_t v3 = {15,40};

    // // vec2_t v4 = {20,30};
    // // vec2_t v5 = {30,20};

    // // vec2_t v6 = {15,40};
    // // vec2_t v7 = {20,40};
    
    
    draw_line(v0.x,v0.y,v1.x,v1.y,1,col_select(255,0,0,20));
    // // draw_line(v2.x,v2.y,v3.x,v3.y,1,col_select(255,0,0,20));

    // // draw_line(v4.x,v4.y,v5.x,v5.y,1,col_select(255,0,0,20));
    // // draw_line(v6.x,v6.y,v7.x,v7.y,1,col_select(255,0,0,20));


    if(cull_method == CULL_BACKFACE){
        draw_line2(v0.x,v0.y,v1.x,v1.y,1,col_select(255,255,0,255));
    //     // draw_fill_triangle(v2.x,v2.y,v3.x,v3.y,1,col_select(255,255,0,255));

    //     // draw_fill_triangle(v4.x,v4.y,v5.x,v5.y,1,col_select(255,255,0,255));
    //     // draw_fill_triangle(v6.x,v6.y,v7.x,v7.y,1,col_select(255,255,0,255));

    //     // draw_fill_triangle(10,10,20,100,1,col_select(255,255,0,255));
    //     // draw_fill_triangle(10,10,200,100,1,col_select(255,255,0,255));
    //     // draw_fill_triangle(10,100,200,10,1,col_select(255,255,0,255));
    //     // draw_fill_triangle(10,10,200,10,1,col_select(255,255,0,255)); 
    }




    

    // draw_triangle(300,100,50,400,500,700,1,line_color);


    render_frame_buffer();  
    SDL_RenderPresent(renderer);
}

  //---------------//
 // main function //
//===============//
int main(void) {      
    is_running = InitializeWindow();
    Setup();  

    while(is_running){       
        time_manager.MeasureTimeStep();
        ProcessInput();  
        while(time_manager.IncTimeStep()){ 
            Update();    
        } 
      
        Render();  
          
    }

    DestroyWindow(); 
    time_manager.log();
    return 0;    
}