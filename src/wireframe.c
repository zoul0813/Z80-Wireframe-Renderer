/*
 * wireframe.c - Draws and rotates a 3D pyramid
 *
 *  Compile with ""cmake""
 *
 *  Author: Samael, 2026
 *  Wireframe and rendering logic: by Alexey Kutepov (alias Tsoding).
 *
 *  License: i don't know and care
 *
 *  Tsoding's Youtube Video: https://youtu.be/qjWkNZ0SXfo
 *
 */

#include <stdint.h>
#include <stddef.h>
#include <zos_sys.h>
#include <zos_vfs.h>
#include <zos_video.h>
#include <zvb_gfx.h>
#include <zvb_dma.h>
#include <keyboard.h>
#include <zos_keyboard.h>
#include "wireframe.h"
#include "shapes/shapes.h"

#define SCREEN_WIDTH 256
#define SCREEN_HEIGHT 240
#define PAGE_SIZE (16u * 1024u)
#define SPEED 8

uint8_t current_page2;
__sfr __at(0xF2) mmu_page2;
__sfr __banked __at(0x9C) vid_mode;
uint8_t __at(0x8000) SCREEN[PAGE_SIZE];
static inline int abs(int v) { return v < 0 ? -v : v; } //How said  i don't have abs?
gfx_context vctx;

q8_8_t dz = I2F(3);   // initial translate in z (1.0)
int8_t angle = 0;    // 0-255 full circle
int8_t angle_step = 4;

static inline void map_vram(uint8_t page) //Page is relative to tileset memory
{
    current_page2 = page;
    mmu_page2 = (VID_MEM_TILESET_ADDR >> 14) + page;
}

uint8_t color = 10;
void screen_write(uint8_t x, uint8_t y)
{
    uint8_t page = y >> 6;                 // Bitshift is cheaper than *255
    uint16_t offset = ((y & 0x3F) << 8) | x;
    map_vram(page);
    SCREEN[offset] = color;
}

int8_t xoffset = 0, yoffset = 0;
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
        if (py >= 0 && py < SCREEN_HEIGHT) {
            screen_write(px, py);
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

zvb_dma_descriptor_t dma_descriptor = {
    .rd_addr_lo = 0,
    .rd_addr_hi = 17,
    .wr_addr_lo = 1,
    .wr_addr_hi = 17,
    .length = 61440,
    .flags.raw = 0b00000001
};

void clear_screen(void)
{
    map_vram(0);
    SCREEN[0] = 0;
    zvb_dma_start_transfer(&dma_descriptor);
}


kb_keys_t key;
uint8_t shape_id = 0;
int main(void)
{
    gfx_error err = gfx_initialize(ZVB_CTRL_VID_MODE_BITMAP_256_MODE, &vctx);
    kb_mode_non_block_raw();

    set_shape(shapes[shape_id]);

    while (1) {
        gfx_wait_vblank(&vctx);
        clear_screen();
        frame();
        gfx_wait_end_vblank(&vctx);

        key = getkey();
        switch(key) {
            case KB_ESC: goto quit;
            case KB_LEFT_ARROW: xoffset-=SPEED; break;
            case KB_RIGHT_ARROW: xoffset+=SPEED; break;
            case KB_UP_ARROW: yoffset-=SPEED; break;
            case KB_DOWN_ARROW: yoffset+=SPEED;
            case KB_KEY_Z: angle_step++; break;
            case KB_KEY_A: angle_step--; break;
            case KB_KEY_Q: {
                color--;
                color &= 0x0F;
            } break;
            case KB_KEY_W: {
                color++;
                color &= 0x0F;
            } break;
            case KB_KEY_SPACE: {
                shape_id++;
                if(shape_id >= shapes_len) shape_id = 0;
                set_shape(shapes[shape_id]);
            } break;
        }

    } //Mainloop
quit:
    kb_mode_default();
    ioctl(DEV_STDOUT, CMD_RESET_SCREEN, NULL);
    return 0;
}
