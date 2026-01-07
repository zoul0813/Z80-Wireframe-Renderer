#include <stdint.h>
#include "../wireframe.h"

static const Vec3 vs[] = {
    //top
    { 0,    256,  0  }, // 0
    // bottom
    {-255, -256, -256},// rear left
    { 255, -256, -256},// rear right
    {-255, -256,  256},// front left
    { 255, -256,  256} // front right
};

static const uint8_t face0[] = {1,2,0}; // rear
static const uint8_t face1[] = {3,4,0}; // front
static const uint8_t face2[] = {1,2,4,3}; // bottom

static const uint8_t * const fs[] = {
    face0, face1, face2
};

static const uint8_t fs_len[] = {3,3,4};

const Shape shape_pyramid = {
    .vs = vs,
    .vs_count = DIM(vs),
    .fs = fs,
    .fs_len = fs_len,
    .fs_count = DIM(fs),
};