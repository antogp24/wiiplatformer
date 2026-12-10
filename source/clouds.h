#ifndef __CLOUDS_H
#define __CLOUDS_H

#include <stdlib.h>
#include <grrlib.h>
#include "common.h"
#include "animation.h"
#include "particles.h"

#define MAX_CLOUDS 3

typedef struct {
    f32     x [MAX_CLOUDS];
    f32     y [MAX_CLOUDS];
    int frame [MAX_CLOUDS];
    f32  size [MAX_CLOUDS];

    bool deleted;
    Vector2f deleted_pos;
    int deleted_time;

    int count;
} SOA_Clouds;

Rectf clouds_get_rect(SOA_Clouds *c, int index);
void clouds_render(SOA_Clouds *c, int index, GRRLIB_texImg *tex, int time, Vector2f offset);
void clouds_delete(SOA_Clouds *c, int index);
void clouds_update_deleted(SOA_Clouds *c, SOA_Particles *p, int time);
void clouds_append(SOA_Clouds *c, f32 x, f32 y, int frame, f32 size);

#ifdef CLOUDS_IMPL

Rectf clouds_get_rect(SOA_Clouds *c, int index)
{
    f32 scale = c->size[index] * SCALE;
    return (Rectf) {
         c->x[index] - (CLOUDS_SPRITE_W/2 * scale),
         c->y[index] - (CLOUDS_SPRITE_H/2 * scale),
         CLOUDS_SPRITE_W * scale,
         CLOUDS_SPRITE_H * scale,
    };
}

void clouds_render(SOA_Clouds *c, int index, GRRLIB_texImg *tex, int time, Vector2f offset)
{
    anim_update(ANIM_cloud, &c->frame[index], time);
    f32 scale = c->size[index] * SCALE;
    f32 x = c->x[index] - offset.x;
    f32 y = c->y[index] - offset.y;
    GRRLIB_DrawTile(x, y, tex, 0, scale, scale, 0xFFFFFFFF, c->frame[index] % ANIM_cloud.frames);
}

void clouds_delete(SOA_Clouds *c, int index)
{
    c->deleted = true;
    c->deleted_pos = (Vector2f){c->x[index], c->y[index]};
    c->deleted_time = 0;

    memmove(     c->x + index,      c->x + index + 1, sizeof(f32) * (c->count - index));
    memmove(     c->y + index,      c->y + index + 1, sizeof(f32) * (c->count - index));
    memmove( c->frame + index,  c->frame + index + 1, sizeof(int) * (c->count - index));
    memmove(  c->size + index,   c->size + index + 1, sizeof(f32) * (c->count - index));
    c->count -= 1;
}

void clouds_update_deleted(SOA_Clouds *c, SOA_Particles *p, int time)
{
    if (c->deleted) {
        c->deleted_time += 1;

        if (time % 3 == 0) {
            f32 x = c->deleted_pos.x + (randf1() * SCALE * CLOUDS_SPRITE_W/2);
            f32 y = c->deleted_pos.y + (randf1() * SCALE * CLOUDS_SPRITE_H/2);
            particles_append(p, x, y, randf1(), randf1(), randi(SCALE, SCALE+2), PICO8_WHITE);
        }

        if (c->deleted_time >= 30) {
            c->deleted = false;
        }
    }
}

void clouds_append(SOA_Clouds *c, f32 x, f32 y, int frame, f32 size)
{
    if (c->count + 1 > MAX_CLOUDS) clouds_delete(c, 0);

    c->count += 1;

    int last = c->count - 1;
    c->x[last] = x;
    c->y[last] = y;
    c->frame[last] = frame;
    c->size[last] = size;
}

#endif //  CLOUDS_IMPL

#endif //  __CLOUDS_H
