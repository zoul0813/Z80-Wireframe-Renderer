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

#define DIM(a) (sizeof(a) / sizeof(a[0]))

//Math
typedef int16_t q8_8_t;    // 16-bit fixed point value
typedef int32_t q32_t;      // intermediate

// 3D vertex in fixed Q8.8
typedef struct {
    q8_8_t x, y, z;
} Vec3;

extern q8_8_t dz;   // initial translate in z (1.0)
extern int8_t angle;    // 0-255 full circle
extern int8_t angle_step;

#define MAX_VERTS 64  /* choose a safe upper bound for your shapes */

typedef struct {
    const Vec3 *vs;               /* array of Vec3 (Q8.8) */
    uint16_t vs_count;            /* number of items in vs */
    const uint8_t * const *fs;    /* array of pointers to index arrays */
    const uint8_t *fs_len;        /* lengths per face */
    uint16_t fs_count;            /* number of faces */
} Shape;

void set_shape(const Shape *s);
const Shape *get_shape(void);

void frame(void);

#endif
