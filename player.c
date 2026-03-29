/*
    Raycasting on PicoCalc using 16.16 fixed point math

    Functions related to the player

    By   : Geoff
    Date : Mar 2026
    Ver  : 10
*/


#include  "project.h"



//    __________________
// __/ Global variables \__________________________________________________________________________
extern uint8_t  map[MAP_NUM_ROW][MAP_NUM_COL];

player_t        player;


//    _________________
// __/ Local variables \___________________________________________________________________________



// ************************************************************************************************
// **********     LOCAL FUNCTIONS     *************************************************************
// ************************************************************************************************



// ************************************************************************************************
// **********     PUBLIC FUNCTIONS     ************************************************************
// ************************************************************************************************



//    _______________
// __/ Player update \_____________________________________________________________________________
void  player_update(fix16_t delta_time) {

    fix16_t  step_size;
    vec2_t   next;

    if (player.rot_speed != 0) {
        player.rotation += fix_mul_sml(player.rot_speed, delta_time);
        if (player.rotation < ANG_0) {
            player.rotation += ANG_360;
        } else if (player.rotation >= ANG_360) {
            player.rotation -= ANG_360;
        }
        player.direction.x = fix_trig(COS, player.rotation);
        player.direction.y = fix_trig(SIN, player.rotation);
        player.plane.x     = fix_mul_sml(-player.plane_length, -fix_trig(SIN, player.rotation));
        player.plane.y     = fix_mul_sml(-player.plane_length,  fix_trig(COS, player.rotation));
    }

    if (player.move_speed != 0) {
        step_size = fix_mul_sml(player.move_speed, delta_time);
        next.x    = player.location.x + fix_mul_sml(step_size, player.direction.x);
        next.y    = player.location.y + fix_mul_sml(step_size, player.direction.y);
        if (map [fix16_to_int_m(next.y)] [fix16_to_int_m(next.x)] == FLOOR) {
            player.location = next;
        }
    }

    player.move_speed = 0;
    player.rot_speed  = 0;
}


//    ___________________________
// __/ Display player on minimap \_________________________________________________________________
void  player_render_map(void) {

    const fix16_t  length = int_to_fix16_m(10);     //  Length of player direction line

    int  x0, y0, x1, y1;

    x0 = MAP_X + fix16_to_int_m(fix_mul(player.location.x, MAP_TILE_FIX));
    y0 = MAP_Y + fix16_to_int_m(fix_mul(player.location.y, MAP_TILE_FIX));

    x1 = x0 + fix16_to_int_m(fix_mul_sml(length, player.direction.x));
    y1 = y0 + fix16_to_int_m(fix_mul_sml(length, player.direction.y));

    draw_line(x0, y0, x1, y1, COLOUR_RED);                  //  Rotation
    draw_rect_filled(x0 - 1, y0 - 1, 3, 3, COLOUR_RED);     //  Player
}


//    ___________________
// __/ Initialize player \_________________________________________________________________________
void  player_initialize(void) {

    player.location.x         = int_to_fix16_m(MAP_NUM_COL+1) >> 1;
    player.location.y         = int_to_fix16_m(MAP_NUM_ROW) >> 1;

    player.rotation           = ANG_90;                             //  Facing +Y
    player.direction.x        = fix_trig(COS, player.rotation);
    player.direction.y        = fix_trig(SIN, player.rotation);

    player.plane_length       = fix_trig(TAN, FOV_ANGLE / 2);
    player.plane.x            = fix_mul_sml(-player.plane_length, -fix_trig(SIN, player.rotation));
    player.plane.y            = fix_mul_sml(-player.plane_length,  fix_trig(COS, player.rotation));

    player.rot_speed          = 0;
    player.rot_speed_default  = ANG_360;                            //  Degrees per second

    player.move_speed         = 0;
    player.move_speed_default = int_to_fix16_m(6);                  //  Map grids per second
}

