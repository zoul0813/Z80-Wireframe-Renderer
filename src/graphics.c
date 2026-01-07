/*
 * graphics.c - RAM-backed framebuffer utilities
 */

#include <stdint.h>
#include <zos_sys.h>
#include <zos_video.h>
#include <zvb_dma.h>
#include "graphics.h"
#include "wireframe.h"

static uint8_t framebuffer_pages[FRAMEBUFFER_PAGE_COUNT];
static uint8_t __at(0x8000) framebuffer_window[PAGE_SIZE];

static zvb_dma_descriptor_t dma_descriptor = {
    .rd_addr_lo = 0,
    .rd_addr_hi = 0,
    .wr_addr_lo = 0,
    .wr_addr_hi = 0,
    .length = 0,
    .flags.raw = 0b00000001
};

static gfx_context *vctx;

static inline int abs(int v) { return v < 0 ? -v : v; } //How said  i don't have abs?

void draw_pixel(uint8_t x, uint8_t y, uint8_t color)
{
    uint8_t page = y >> 6;                 // Bitshift is cheaper than *255
    uint16_t offset = ((y & 0x3F) << 8) | x;
    pmap(framebuffer_pages[page], framebuffer_window);
    framebuffer_window[offset] = color;
}

extern int8_t xoffset, yoffset;
extern uint8_t color;

void draw_line(line_t *line)
{
    int dx, dy, sx, sy, err, e2;

    dx = abs(line->sb.y - line->sa.y);
    dy = abs(line->sb.x - line->sa.x);
    sx = (line->sa.y < line->sb.y) ? 1 : -1;
    sy = (line->sa.x < line->sb.x) ? 1 : -1;
    err = dx - dy;

    while (1) {

        uint8_t px = (uint8_t)line->sa.x + (int)xoffset;
        uint8_t py = (uint8_t)line->sa.y + (int)yoffset;
        if (py < SCREEN_HEIGHT) {
            draw_pixel(px, py, color);
        }

        if (line->sa.y == line->sb.y && line->sa.x == line->sb.x)
            break;
        e2 = err << 1;
        if (e2 > -dy) {
            err -= dy;
            line->sa.y += sx;
        }
        if (e2 < dx) {
            err += dx;
            line->sa.x += sy;
        }
    }
}

void clear_screen(void)
{
    for (uint8_t page = 0; page < FRAMEBUFFER_PAGE_COUNT; page++) {
        pmap(framebuffer_pages[page], framebuffer_window);
        framebuffer_window[0] = 0;
        uint32_t page_phys = zvb_dma_virt_to_phys(framebuffer_window);
        zvb_dma_set_read(&dma_descriptor, page_phys);
        zvb_dma_set_write(&dma_descriptor, page_phys + 1);
        dma_descriptor.length = PAGE_SIZE - 1;
        zvb_dma_start_transfer(&dma_descriptor);
    }
}

void framebuffer_blit(void)
{
    gfx_wait_vblank(vctx);
    for (uint8_t page = 0; page < FRAMEBUFFER_PAGE_COUNT; page++) {
        pmap(framebuffer_pages[page], framebuffer_window);
        zvb_dma_set_read_virt(&dma_descriptor, framebuffer_window);
        zvb_dma_set_write(&dma_descriptor,
                          (uint32_t)VID_MEM_TILESET_ADDR + ((uint32_t)page * PAGE_SIZE));
        dma_descriptor.length = PAGE_SIZE;
        zvb_dma_start_transfer(&dma_descriptor);
    }
    gfx_wait_end_vblank(vctx);
}

zos_err_t framebuffer_init(gfx_context *ctx)
{
    vctx = ctx;
    for (uint8_t i = 0; i < FRAMEBUFFER_PAGE_COUNT; i++) {
        zos_err_t err = palloc(&framebuffer_pages[i]);
        if (err) {
            while (i > 0) {
                i--;
                pfree(framebuffer_pages[i]);
            }
            return err;
        }
    }
    pmap(framebuffer_pages[0], framebuffer_window);
    return ERR_SUCCESS;
}
