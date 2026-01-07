#ifndef MATH_STUFF_H
#define MATH_STUFF_H

#include <stdint.h>

//Screen
#define SCREEN_WIDTH 256
#define SCREEN_HEIGHT 240

#define FP_SHIFT 8
#define FP_ONE   (1 << FP_SHIFT)   //256

// Convert integer to fixed
#define I2F(i) ((q8_8_t)((i) << FP_SHIFT))
// Convert fixed to integer (floor)
#define F2I(f) ((int16_t)((f) >> FP_SHIFT))

//Math
typedef int16_t q8_8_t;    // 16-bit fixed point value
typedef int32_t q32_t;      // intermediate

// 3D vertex in fixed Q8.8
typedef struct {
    q8_8_t x, y, z;
} Vec3;

// 2D point in integer screen coords
typedef struct {
    int16_t x, y;
} Point2i;


typedef struct {
    Point2i sa;
    Point2i sb;
} line_t;

extern q8_8_t dz;   // initial translate in z (1.0)
extern int8_t angle;    // 0-255 full circle
extern int8_t angle_step;

void frame(void);
void clear_screen(void);
void draw_line(line_t* line);

#endif