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
#include <zos_vfs.h>
#include <zos_video.h>
#include <zvb_gfx.h>
#include <keyboard.h>
#include <zos_keyboard.h>
#include "graphics.h"
#include "wireframe.h"
#include "shapes/shapes.h"

#define SPEED 8

gfx_context vctx;
int8_t angle = 0;    // 0-255 full circle
int8_t angle_step = 4;
uint8_t translate = 3;
q8_8_t dz = I2F(3);   // initial translate in z (1.0)
uint8_t color = 10;
int8_t xoffset = 0, yoffset = 0;
kb_keys_t key;
uint8_t shape_id = 0;

int main(void)
{
    zos_err_t err = gfx_initialize(ZVB_CTRL_VID_MODE_BITMAP_256_MODE, &vctx);
    if(err) return err | 0x80;

    err = framebuffer_init(&vctx);
    if(err) return err;

    kb_mode_non_block_raw();

    set_shape(shapes[shape_id]);

    while (1) {
        clear_screen();
        frame();
        framebuffer_blit();

        key = getkey();
        switch(key) {
            case KB_ESC: goto quit;
            case KB_LEFT_ARROW: {
                xoffset-=SPEED;
            } break;
            case KB_RIGHT_ARROW: {
                xoffset+=SPEED;
            } break;
            case KB_UP_ARROW: {
                yoffset-=SPEED;
            } break;
            case KB_DOWN_ARROW: {
                yoffset+=SPEED;
            }; break;
            case KB_KEY_Z: {
                angle_step++;
            } break;
            case KB_KEY_A: {
                angle_step--;
            } break;
            case KB_KEY_S: {
                translate++;
                dz = I2F(translate);
            } break;
            case KB_KEY_X: {
                translate--;
                dz = I2F(translate);
            } break;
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
