#include <iostream>
#include <cmath>
#include "vector.h"

vec3_t vec_rotate(vec3_t v, Axis axis, float angle){    
    if(angle == 0) return v;
    
    vec3_t rotated_vector{0,0,0};
    float sine   = sin(angle);
    float cosine = cos(angle);   

    if(axis == X_AXIS){
        rotated_vector = {
        .x = v.x,
        .y = v.y * cosine - v.z*sine,
        .z = v.y * sine   + v.z*cosine
        };
	}	 

    if(axis == Y_AXIS){
        rotated_vector = {
        .x = v.x * cosine - v.z * sine,
        .y = v.y,
        .z = v.x * sine   + v.z* cosine
        };
    }  

    if(axis == Z_AXIS){
        rotated_vector = {
        .x = v.x * cosine - v.y*sine,
        .y = v.x * sine   + v.y*cosine,
        .z = v.z        
        };
    }
    return rotated_vector;
}

vec3_t vec_rotate(vec3_t v,vec3_t angles){
    vec3_t rotated_vector{0,0,0};
    rotated_vector = vec_rotate(v             ,X_AXIS,angles.x);
    rotated_vector = vec_rotate(rotated_vector,Y_AXIS,angles.y);
    rotated_vector = vec_rotate(rotated_vector,Z_AXIS,angles.z);  
    return rotated_vector;
}

vec2_t vec_rotate(vec2_t v, float angle){    
    if(angle == 0) return v;
    
    vec2_t rotated_vector{0,0};
    float sine   = sin(angle);
    float cosine = cos(angle);  

        rotated_vector = {
        .x = v.x * cosine - v.y*sine,
        .y = v.x * sine   + v.y*cosine,         
        };

    return rotated_vector;
}

vec3_t cross(const vec3_t& a, const vec3_t& b) {    
    vec3_t result = {
                      a.y * b.z - a.z * b.y,
                      a.z * b.x - a.x * b.z,
                      a.x * b.y - a.y * b.x
                    };

    return result;
}

float dot(vec3_t a, vec3_t b) {    
    float result = {a.x * b.x + a.y * b.y + a.z * b.z};
    return result;
}

float dot(vec2_t a, vec2_t b) {    
    float result = {a.x * b.x + a.y * b.y};
    return result;
}

float vec_length(vec3_t v) {   
    return  sqrt(v.x*v.x + v.y*v.y + v.z*v.z);
}

float vec_length(vec2_t v) {   
    return  sqrt(v.x*v.x + v.y*v.y);
}

vec3_t vec_add(vec3_t a, vec3_t b) {
    vec3_t result = {a.x + b.x, a.y + b.y, a.z + b.z};
    return result;
}
vec2_t vec_add(vec2_t a, vec2_t b) {
    vec2_t result = {a.x + b.x, a.y + b.y};
    return result;
}

vec3_t vec_sub(vec3_t a, vec3_t b) {
    vec3_t result = {a.x - b.x, a.y - b.y, a.z - b.z};
    return result;
}
vec2_t vec_sub(vec2_t a, vec2_t b) {
    vec2_t result = {a.x - b.x, a.y - b.y};
    return result;
}

vec3_t vec_mul(vec3_t a, float factor){
    vec3_t result = {a.x * factor, a.y * factor , a.z * factor};
    return result;
}
vec2_t vec_mul(vec2_t a, float factor) {
    vec2_t result = {a.x * factor, a.y * factor };
    return result;
}

vec3_t vec_div(vec3_t a, float factor){
    vec3_t result = {a.x / factor, a.y / factor , a.z / factor};
    return result;
}
vec2_t vec_div(vec2_t a, float factor){
    vec2_t result = {a.x / factor, a.y / factor };
    return result;
}

void normalize(vec3_t& v) {
    vec3_t result{};

    const float length = sqrt(v.x*v.x + v.y*v.y + v.z*v.z);
    result.x = v.x / length;
    result.y = v.y / length;
    result.z = v.z / length;
}

void normalize(vec2_t& v) {
    vec2_t result{};
    const float length = sqrt(v.x*v.x + v.y*v.y);
    result.x = v.x / length;
    result.y = v.y / length;  
}




void vec_print(vec3_t v) {
    printf("vec3_t = %f, %f, %f \n", v.x, v.y, v.z);
}
void vec_print(vec2_t v) {
    printf("vec2_t = %f, %f, \n", v.x, v.y);
}


  //--------------------//
 // Operator Overloads //
//====================//

  //--------------------//
 // vec3_t Overloads   //
//====================//
vec3_t operator-(vec3_t a, vec3_t b){
    return vec_sub(a,b);
}
vec3_t operator+(vec3_t a, vec3_t b){
    return vec_add(a,b);
}
vec3_t operator*(vec3_t a, float b)
{
    return vec_mul(a,b);
}
vec3_t operator*(float b, vec3_t a)
{
    return vec_mul(a,b);
}
vec3_t operator/(vec3_t a, float b){
    return vec_div(a,b);
}
vec3_t operator/(float b, vec3_t a){
    return vec_div(a,b);
}
vec3_t operator/=(vec3_t a, float b){
    return vec_div(a,b);
}
vec3_t operator/=(float b, vec3_t a){
    return vec_div(a,b);
}

  //--------------------//
 // vec2_t Overloads   //
//====================//

vec2_t operator+(vec2_t a, vec2_t b){
    return vec_add(a,b);
}
vec2_t operator-(vec2_t a, vec2_t b){
    return vec_sub(a,b);
}
vec2_t operator*(vec2_t a, float b){
    return vec_mul(a,b);
}
vec2_t operator*(float b, vec2_t a){
    return vec_mul(a,b);
}
vec2_t operator/(vec2_t a, float b){
    return vec_div(a,b);
}
vec2_t operator/(float b, vec2_t a){
    return vec_div(a,b);
}
vec2_t operator/=(vec2_t a, float b){
    return vec_div(a,b);
}
vec2_t operator/=(float b, vec2_t a){
    return vec_div(a,b);
}


