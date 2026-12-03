#pragma once

struct vec2_t{
    float x;
    float y;
};


struct vec3_t{
    float x;
    float y;
    float z;

};

vec2_t operator+(vec2_t a, vec2_t b);
vec2_t operator-(vec2_t a, vec2_t b);
vec2_t operator*(vec2_t a, float b);
vec2_t operator* (float b, vec2_t a);
vec2_t operator/ (vec2_t a, float b);
vec2_t operator/=(vec2_t a, float b);
vec2_t operator/ (float b, vec2_t a);
vec2_t operator/=(float b, vec2_t a);


vec3_t operator-(vec3_t a, vec3_t b);
vec3_t operator+(vec3_t a, vec3_t b);
vec3_t operator*(vec3_t a, float b);
vec3_t operator*(float b, vec3_t a);
vec3_t operator/(vec3_t a, float b);
vec3_t operator/(float b, vec3_t a);
vec3_t operator/=(vec3_t a, float b);
vec3_t operator/=(float b, vec3_t a);

inline vec3_t from_vec2(const vec2_t &v) {
    vec3_t result = {v.x,v.y,0};
    return result;
}

enum Axis{
    X_AXIS = 0,
    Y_AXIS = 1,
    Z_AXIS = 2
};

vec3_t vec_rotate(vec3_t v, Axis axis, float angle);
vec3_t vec_rotate(vec3_t v, vec3_t angles);
vec2_t vec_rotate(vec2_t v, float angle);

vec3_t cross(const vec3_t& a,const vec3_t& b);

float        dot(vec3_t a, vec3_t b);
float vec_length(vec3_t v);
vec3_t   vec_add(vec3_t a, vec3_t b);
vec3_t   vec_sub(vec3_t a, vec3_t b);
vec3_t   vec_mul(vec3_t a, float factor);
vec3_t   vec_div(vec3_t a, float factor);
void  normalize(vec3_t& v);

void   vec_print(vec3_t v);

float        dot(vec2_t a, vec2_t b);
float vec_length(vec2_t v);
vec2_t   vec_add(vec2_t a, vec2_t b);
vec2_t   vec_sub(vec2_t a, vec2_t b);
vec2_t   vec_mul(vec2_t a, float factor);
vec2_t   vec_div(vec2_t a, float factor);
void  normalize(vec2_t& v);

void   vec_print(vec2_t v);








