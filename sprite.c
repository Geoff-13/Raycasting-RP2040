/*
    Raycasting on PicoCalc using 16.16 fixed point math

    Functions related to the sprites

    By   : Geoff
    Date : Mar 2026
    Ver  : 10
*/


#include  "project.h"



//    __________________
// __/ Global variables \__________________________________________________________________________
extern player_t   player;
extern uint8_t    map[MAP_NUM_ROW][MAP_NUM_COL];
extern ray_t      rays[NUM_RAYS];
extern texture_t  textures[NUM_TEXTURES];
extern fix16_t    proj_plane_distance;              //  From wall.c
extern col565_t   *window_buffer;                   //  From drawing.c


//    _________________
// __/ Local variables \___________________________________________________________________________

static sprite_t  sprites[NUM_SPRITES] = {
    {.x = float_to_fix16_m(10.00f), .y = float_to_fix16_m( 9.84f), .texture = 8},   //  0 Barrel
    {.x = float_to_fix16_m(10.31f), .y = float_to_fix16_m(10.78f), .texture = 8},   //  1 Barrel
    {.x = float_to_fix16_m( 3.91f), .y = float_to_fix16_m( 9.38f), .texture = 9},   //  2 Light
    {.x = float_to_fix16_m( 3.91f), .y = float_to_fix16_m( 9.38f), .texture = 10},  //  3 Table
    {.x = float_to_fix16_m( 4.69f), .y = float_to_fix16_m( 6.25f), .texture = 11},  //  4 Guard
    {.x = float_to_fix16_m( 1.41f), .y = float_to_fix16_m( 1.41f), .texture = 12}   //  5 Armour
};

static int  visible_indexes[NUM_SPRITES];
static int  visible_count;


// ************************************************************************************************
// **********     LOCAL FUNCTIONS     *************************************************************
// ************************************************************************************************



// ************************************************************************************************
// **********     PUBLIC FUNCTIONS     ************************************************************
// ************************************************************************************************


//    _______________
// __/ Sprite render \_____________________________________________________________________________
void  sprite_update(void) {

    vec2_t    sprite_dir;
    fix16_t   perp_distance;
    fix16_t   cross, cos_theta, inv_dist;
    int       sprite_centre;
    int       size, top, bottom, left, right;

    //  Find the visible sprites
    visible_count = 0;
    for (int i = 0; i < NUM_SPRITES; ++i) {

        //  Use dot product to decide if sprite in front or behind
        sprite_dir.x  = sprites[i].x - player.location.x;
        sprite_dir.y  = sprites[i].y - player.location.y;

        sprites[i].distance = fix_root(fix_sqr(sprite_dir.x) + fix_sqr(sprite_dir.y));
        inv_dist            = fix_div(FIX_ONE, sprites[i].distance);
        sprite_dir.x        = fix_mul(sprite_dir.x, inv_dist);      //  Normalize sprite_dir
        sprite_dir.y        = fix_mul(sprite_dir.y, inv_dist);

        cos_theta = fix_mul(player.direction.x, sprite_dir.x) + fix_mul(player.direction.y, sprite_dir.y);    //  Dot product = cos of theta between normalized vectors

        if (cos_theta > 0) {                                        //  Only continue checks if in front
            perp_distance = fix_mul(sprites[i].distance, cos_theta);
            size          = fix16_to_int_m(fix_div(proj_plane_distance, perp_distance));

            //  Use cross product to differentiate between left and right
            cross = fix_mul(player.direction.x, sprite_dir.y) - fix_mul(player.direction.y, sprite_dir.x);

            if (cross > 0) {
                sprite_centre = WINDOW_WIDTH / 2 + fix16_to_int_m(fix_mul(fix_tan_from_cos(cos_theta), proj_plane_distance));
            } else {
                sprite_centre = WINDOW_WIDTH / 2 - fix16_to_int_m(fix_mul(fix_tan_from_cos(cos_theta), proj_plane_distance));

            }

            left  = sprite_centre - size / 2;
            right = left + (size - 1);

            //        right edge inside window        ||       left edge inside window        ||          wider than window
            if ((right >= 0 && right < WINDOW_WIDTH)  ||  (left >= 0 && left < WINDOW_WIDTH)  ||  (right > WINDOW_WIDTH && left < 0)) {
                top      = (WINDOW_HEIGHT - size) / 2;
                bottom   = top + (size - 1);

                if (size < WINDOW_HEIGHT) {
                    sprites[i].plot_top    = top;
                    sprites[i].plot_bottom = bottom;
                } else {
                    sprites[i].plot_top    = 0;
                    sprites[i].plot_bottom = WINDOW_HEIGHT;
                }

                if (left > 0) {
                    sprites[i].plot_left = left;
                } else {
                    sprites[i].plot_left = 0;
                }

                if (right < WINDOW_WIDTH - 1) {
                    sprites[i].plot_right = right;
                } else {
                    sprites[i].plot_right = WINDOW_WIDTH - 1;
                }

                sprites[i].texture_step  = fix_div(TEX_SIZE_FIX, int_to_fix16_m(size - 1)) - 1;     //  Reduce by 1/65536 so repeated additions don't exceed sprite size
                sprites[i].texture_x     = fix_mul(sprites[i].texture_step, int_to_fix16_m(sprites[i].plot_left - left));
                sprites[i].texture_y_top = fix_mul(sprites[i].texture_step, int_to_fix16_m(sprites[i].plot_top - top));

                visible_indexes[visible_count] = i;
                ++visible_count;
            }
        }
    }

    //  Sort the sprites for back to front rendering
    if (visible_count > 1) {
        //  Simple bubble sort  (too few sprites to worry about faster sort)
        for (int i = 0; i < visible_count - 1; ++i) {
            for (int j = i + 1; j < visible_count; ++j) {
                if (sprites[visible_indexes[i]].distance < sprites[visible_indexes[j]].distance) {
                    swap_m(visible_indexes[i], visible_indexes[j]);
                }
            }
        }
    }
}

/*
//    _____________________
// __/ Sprite render slice \_______________________________________________________________________
void  sprite_render_slice(int num) {                        //  Plot sprites column by column

    fix16_t   texture_x, texture_y, y_offset;
    col565_t  colour;
    sprite_t  current_sprite;
    int       slice_top, slice_bottom;

    slice_top    = num * SLICE_HEIGHT;
    slice_bottom = slice_top + SLICE_HEIGHT - 1;

    for (int i = 0; i < visible_count; ++i) {
        current_sprite = sprites[visible_indexes[i]];       //  Sprites are small, so no big deal making a copy
        //  Only render if the slice has some of the sprite, which may be transparent
        if (slice_bottom > current_sprite.plot_top  &&  slice_top < current_sprite.plot_bottom) {
            texture_x      = current_sprite.texture_x;
            y_offset       = fix_mul(current_sprite.texture_step, int_to_fix16_m(slice_top < current_sprite.plot_top ? 0 : slice_top - current_sprite.plot_top));
            for (int col = current_sprite.plot_left; col <= current_sprite.plot_right; ++col) {
                //  Only render this column if the sprite is closer than the ray hit distance and this column of the sprite isn't transparent
                if (current_sprite.distance < rays[col].hit_distance  &&  textures[current_sprite.texture].texels[fix16_to_int_m(texture_x)] != TRANSP_FLAG) {
                    texture_y = current_sprite.texture_y_top + y_offset;
                    for (int row = MAX_m(current_sprite.plot_top, slice_top); row <= MIN_m(current_sprite.plot_bottom, slice_bottom); ++row) {
                        colour = textures[current_sprite.texture].texels[fix16_to_int_m(texture_x) + fix16_to_int_m(texture_y) * TEXTURE_SIZE];
                        if (colour != TRANSPARENT) {
                            window_buffer[col + row * WINDOW_WIDTH] = colour;
                        }
                        texture_y += current_sprite.texture_step;
                    }
                }
                texture_x += current_sprite.texture_step;
            }   //  End column render
        }
    }           //  End sprite render
}
*/


//    _____________________
// __/ Sprite render slice \_______________________________________________________________________
void  sprite_render_slice(int num) {                        //  Plot sprites row by row (faster by taking advantage of fully transparent rows)

    fix16_t   texture_x, texture_y, y_offset;
    col565_t  colour;
    sprite_t  current_sprite;
    int       slice_top, slice_bottom;

    slice_top    = num * SLICE_HEIGHT;
    slice_bottom = slice_top + SLICE_HEIGHT - 1;

    for (int i = 0; i < visible_count; ++i) {
        current_sprite = sprites[visible_indexes[i]];       //  Sprites are small, so no big deal making a copy
        //  Only render if the slice has some of the sprite, which may be transparent
        if (slice_bottom > current_sprite.plot_top  &&  slice_top < current_sprite.plot_bottom) {
            y_offset       = fix_mul(current_sprite.texture_step, int_to_fix16_m(slice_top < current_sprite.plot_top ? 0 : slice_top - current_sprite.plot_top));
            texture_y      = current_sprite.texture_y_top + y_offset;
            for (int row = MAX_m(current_sprite.plot_top, slice_top); row <= MIN_m(current_sprite.plot_bottom, slice_bottom); ++row) {
                //  Only render this row if this row of the sprite isn't transparent
                if (textures[current_sprite.texture].texels[fix16_to_int_m(texture_y) * TEXTURE_SIZE] != TRANSP_FLAG) {
                    texture_x = current_sprite.texture_x;
                    for (int col = current_sprite.plot_left; col <= current_sprite.plot_right; ++col) {
                        //  Only render this column if the sprite is closer than the ray hit distance
                        if (current_sprite.distance < rays[col].hit_distance) {
                            colour = textures[current_sprite.texture].texels[fix16_to_int_m(texture_x) + fix16_to_int_m(texture_y) * TEXTURE_SIZE];
                            if (colour != TRANSPARENT) {
                                window_buffer[col + row * WINDOW_WIDTH] = colour;
                            }
                        }
                        texture_x += current_sprite.texture_step;
                    }
                }
                texture_y += current_sprite.texture_step;
            }
        }
    }
}


//    ___________________
// __/ Sprite map render \_________________________________________________________________________
void sprite_render_map(void) {

    int  row, col;

    for (int i = 0; i < NUM_SPRITES; ++i) {

        col = MAP_X + fix16_to_int_m(fix_mul(sprites[i].x, MAP_TILE_FIX));
        row = MAP_Y + fix16_to_int_m(fix_mul(sprites[i].y, MAP_TILE_FIX));

        draw_rect_filled(col - 1, row - 1, 3, 3, COLOUR_GREEN);
    }
}
