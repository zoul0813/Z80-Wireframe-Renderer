#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <stdint.h>
#include <zos_sys.h>
#include <zvb_gfx.h>

#define PAGE_SIZE (16u * 1024u)
#define FRAMEBUFFER_PAGE_COUNT 4



// 2D point in integer screen coords
typedef struct {
    int16_t x, y;
} Point2i;

typedef struct line_t {
    Point2i sa;
    Point2i sb;
} line_t;

zos_err_t framebuffer_init(gfx_context *ctx);
void framebuffer_blit(void);
void clear_screen(void);
void draw_pixel(uint8_t x, uint8_t y, uint8_t color);
void draw_line(line_t *line);

#endif
