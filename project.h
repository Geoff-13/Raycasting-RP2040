/*
    Raycasting on PicoCalc using 16.16 fixed point math

    By   : Geoff
    Date : Mar 2026
    Ver  : 10
*/

#pragma once



//    __________
// __/ Includes \__________________________________________________________________________________
#include  <stdio.h>
#include  <stdlib.h>
#include  <stdbool.h>                       //  Standard booleans (bool, true, false)
#include  <ctype.h>                         //  For toupper() used in process_input

#include  "drivers/drivers.h"               //  Blair's driver code
#include  "fix_math/fix_math.h"             //  Fix point 16.16 math routines


//    _________
// __/ Defines \___________________________________________________________________________________

#define  WINDOW_WIDTH   320                 //  Same as LCD_WIDTH
#define  WINDOW_HEIGHT  200                 //  For an old-school 320x200 look

#define  NUM_SLICES     10                  //  Must be a even divisor of WINDOW_HEIGHT
#define  SLICE_HEIGHT   (WINDOW_HEIGHT / NUM_SLICES)

#define  WINDOW_TOP     ((LCD_HEIGHT - WINDOW_HEIGHT) / 2)      //  Vertical centre
//#define  WINDOW_TOP   (LCD_HEIGHT - WINDOW_HEIGHT)            //  DEBUG  more room for printf's

#define  MAP_NUM_ROW    13                  //  See array in map.c
#define  MAP_NUM_COL    20
#define  MAP_TILE_SIZE  MIN_m((WINDOW_HEIGHT / MAP_NUM_ROW), (WINDOW_WIDTH / MAP_NUM_COL))

#define  MAP_TILE_FIX   (int_to_fix16_m(MAP_TILE_SIZE))
#define  MAP_X          ((WINDOW_WIDTH - MAP_NUM_COL * MAP_TILE_SIZE) / 2)      //  Top left coordinates to centre minimap
#define  MAP_Y          ((WINDOW_HEIGHT - MAP_NUM_ROW * MAP_TILE_SIZE) / 2)

#define  FLOOR          0                   //  Value used in map[][] for floor
#define  TRANSPARENT    0xF81F              //  Transparent colour for sprites in col565_t format
#define  TRANSP_FLAG    0xF81E              //  Colour to indicate entire row or column is transparent.  Only used in first pixel of a row or column

#define  FOV_ANGLE      ANG_60              //  fix16_t format
#define  NUM_RAYS       WINDOW_WIDTH
#define  STEP_FACTOR    0x0000019B          //  2 * (1 / 319) = 0.006271 in fix16_t format

#define  TEXTURE_SIZE   64                  //  Only square textures
#define  TEX_SIZE_FIX   (int_to_fix16_m(TEXTURE_SIZE))
#define  NUM_TEXTURES   13                  //  8 wall textures, 5 sprite textures
#define  NUM_SPRITES    6                   //  See sprite.c for locations and types


//    __________
// __/ Typedefs \__________________________________________________________________________________

typedef struct {        //  vec2_t
    fix16_t  x;
    fix16_t  y;
} vec2_t;

typedef struct {        //  player_t
    vec2_t   location;
    vec2_t   direction;
    vec2_t   plane;
    fix16_t  plane_length;
    fix16_t  rotation;              //  Degrees to match trig lookup tables
    fix16_t  rot_speed;
    fix16_t  rot_speed_default;
    fix16_t  move_speed;
    fix16_t  move_speed_default;
} player_t;

typedef struct {        // ray_t
    vec2_t   hit;
    fix16_t  hit_distance;
    fix16_t  cos_factor;            //  Constant set during initialization
    fix16_t  perp_distance;
    int      texture_number;
    fix16_t  texture_offset;
    bool     vert_hit;
} ray_t;

typedef struct {        //  sprite_t
    fix16_t  x;
    fix16_t  y;
    fix16_t  distance;
    int      texture;
    fix16_t  texture_x;
    fix16_t  texture_y_top;
    fix16_t  texture_step;
    int      plot_top;
    int      plot_bottom;
    int      plot_left;
    int      plot_right;
} sprite_t;

typedef struct {        //  strip_t
    int      wall_top;
    int      wall_bottom;
    int      plot_top;
    int      plot_bottom;
    int      tex_col;
    fix16_t  tex_row;
    fix16_t  tex_step;
}  strip_t;

typedef struct {        //  texture_t
    col565_t  texels[TEXTURE_SIZE * TEXTURE_SIZE];
} texture_t;


//    ___________
// __/ drawing.c \_________________________________________________________________________________
void  draw_initialize       (void);
void  draw_cleanup          (void);

void  draw_clear_buffer     (void);
void  draw_window_buffer    (void);
void  draw_buffer_slice     (int i);

void  draw_line             (int x0, int y0, int x1, int y1, col565_t colour);
void  draw_vert_line        (int col, int top, int bottom, col565_t colour);

void  draw_rect_filled      (int x, int y, int width, int height, col565_t colour);


//    _____________
// __/ dual_core.c \_______________________________________________________________________________
void  dual_initialize       (void);


//    _______
// __/ map.c \_____________________________________________________________________________________
bool  map_is_floor          (int row, int col);
void  map_render            (void);


//    __________
// __/ player.c \__________________________________________________________________________________
void  player_initialize     (void);

void  player_update         (fix16_t delta_time);
void  player_render_map     (void);


//    _______
// __/ ray.c \_____________________________________________________________________________________
void  ray_initialize        (void);

void  ray_update            (void);
void  ray_render_map        (void);


//    __________
// __/ sprite.c \__________________________________________________________________________________
void  sprite_update         (void);
void  sprite_render_slice   (int i);
void  sprite_render_map     (void);


//    ________
// __/ wall.c \____________________________________________________________________________________
void  wall_initialize       (void);

void  wall_update           (void);
void  wall_render_slice     (int i);

