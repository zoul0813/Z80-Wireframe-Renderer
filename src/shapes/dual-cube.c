#include <stdint.h>
#include "../wireframe.h"

static const Vec3 vs[] = {
    // äußerer Würfel (Kantenlänge 512)
    {-256,-256,-256}, // 0
    { 256,-256,-256}, // 1
    { 256, 256,-256}, // 2
    {-256, 256,-256}, // 3
    {-256,-256, 256}, // 4
    { 256,-256, 256}, // 5
    { 256, 256, 256}, // 6
    {-256, 256, 256}, // 7

    // innerer Würfel (Kantenlänge 128)
    {-64,-64,-64}, // 8
    { 64,-64,-64}, // 9
    { 64, 64,-64}, // 10
    {-64, 64,-64}, // 11
    {-64,-64, 64}, // 12
    { 64,-64, 64}, // 13
    { 64, 64, 64}, // 14
    {-64, 64, 64}  // 15
};

// äußerer Würfel
static const uint8_t face0[] = {0,1,2,3}; // back
static const uint8_t face1[] = {4,5,6,7}; // front
static const uint8_t face2[] = {0,1,5,4}; // bottom
static const uint8_t face3[] = {3,2,6,7}; // top
static const uint8_t face4[] = {0,3,7,4}; // left
static const uint8_t face5[] = {1,2,6,5}; // right

// innerer Würfel
static const uint8_t face6[]  = { 8, 9,10,11};
static const uint8_t face7[]  = {12,13,14,15};
static const uint8_t face8[]  = { 8, 9,13,12};
static const uint8_t face9[]  = {11,10,14,15};
static const uint8_t face10[] = { 8,11,15,12};
static const uint8_t face11[] = { 9,10,14,13};

static const uint8_t * const fs[] = {
    face0, face1, face2, face3, face4, face5,
    face6, face7, face8, face9, face10, face11
};

static const uint8_t fs_len[] = {
    4,4,4,4,4,4,
    4,4,4,4,4,4
};

const Shape shape_dual_cube = {
    .vs = vs,
    .vs_count = DIM(vs),
    .fs = fs,
    .fs_len = fs_len,
    .fs_count = DIM(fs),
};