#include "../wireframe.h"

extern const Shape shape_cube;
extern const Shape shape_pyramid;
extern const Shape shape_dual_cube;

const Shape* shapes[] = {
  &shape_pyramid,
  &shape_cube,
  &shape_dual_cube
};

uint8_t shapes_len = DIM(shapes);