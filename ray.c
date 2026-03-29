/*
    Raycasting on PicoCalc using 16.16 fixed point math

    Functions related to the rays

    By   : Geoff
    Date : Mar 2026
    Ver  : 10
*/


#include  "project.h"



//    __________________
// __/ Global variables \__________________________________________________________________________
extern uint8_t   map[MAP_NUM_ROW][MAP_NUM_COL];
extern player_t  player;

ray_t            rays[NUM_RAYS];


//    _________________
// __/ Local variables \___________________________________________________________________________



// ************************************************************************************************
// **********     LOCAL FUNCTIONS     *************************************************************
// ************************************************************************************************



// ************************************************************************************************
// **********     PUBLIC FUNCTIONS     ************************************************************
// ************************************************************************************************



//    _____________
// __/ Update rays \_______________________________________________________________________________
void  ray_update(void) {

    vec2_t   ray_direction;
    vec2_t   step;
    vec2_t   intersect;
    vec2_t   offset;
    vec2_t   plane_step;

    ray_direction.x = player.direction.x + player.plane.x;
    ray_direction.y = player.direction.y + player.plane.y;

    plane_step.x = -fix_mul_sml(player.plane.x, STEP_FACTOR);
    plane_step.y = -fix_mul_sml(player.plane.y, STEP_FACTOR);

    for (int i = 0; i < NUM_RAYS; ++i) {

        step.x = fix_div(ray_direction.x, fix_abs(ray_direction.y));            //  Find horizontal hits
        if (ray_direction.y > 0) {
            step.y      = FIX_ONE;
            offset.y    = 0;
            intersect.y = fix_int_part_m(player.location.y) + FIX_ONE;
            intersect.x = player.location.x + fix_mul(step.x, intersect.y - player.location.y);
        } else {
            step.y      = -FIX_ONE;
            offset.y    = -FIX_ONE;
            intersect.y = fix_int_part_m(player.location.y);
            intersect.x = player.location.x + fix_mul(step.x, player.location.y - intersect.y);
        }

        while (map_is_floor(fix16_to_int_m(intersect.y + offset.y), fix16_to_int_m(intersect.x))) {
            intersect.x += step.x;
            intersect.y += step.y;
        }

        rays[i].hit            = intersect;                                     //  Save horizontal hit data
        rays[i].texture_number = map [fix16_to_int_m(intersect.y + offset.y)] [fix16_to_int_m(intersect.x)] - 1;
        if (ray_direction.y > 0) {
            rays[i].texture_offset = FIX_ONE - fix_frac_part_m(intersect.x);
        } else {
            rays[i].texture_offset = fix_frac_part_m(intersect.x);
        }
        rays[i].vert_hit = true;

        step.y = fix_div(ray_direction.y, fix_abs(ray_direction.x));            //  Find vertical hits
        if (ray_direction.x > 0) {
            step.x      = FIX_ONE;
            offset.x    = 0;
            intersect.x = fix_int_part_m(player.location.x) + FIX_ONE;
            intersect.y = player.location.y + fix_mul(step.y, intersect.x - player.location.x);
        } else {
            step.x      = -FIX_ONE;
            offset.x    = -FIX_ONE;
            intersect.x = fix_int_part_m(player.location.x);
            intersect.y = player.location.y + fix_mul(step.y, player.location.x - intersect.x);
        }

        while (map_is_floor(fix16_to_int_m(intersect.y), fix16_to_int_m(intersect.x + offset.x))) {
            intersect.x += step.x;
            intersect.y += step.y;
        }

        if (fix_abs(player.location.x - intersect.x) < fix_abs(player.location.x - rays[i].hit.x)) {    //  Update data only if vertical hit is closer
            rays[i].hit            = intersect;
            rays[i].texture_number = map [fix16_to_int_m(intersect.y)] [fix16_to_int_m(intersect.x + offset.x)] - 1;
            if (ray_direction.x > 0) {
                rays[i].texture_offset = FIX_ONE - fix_frac_part_m(intersect.y);
            } else {
                rays[i].texture_offset = fix_frac_part_m(intersect.y);
            }
            rays[i].vert_hit = false;
        }

        rays[i].hit_distance  = fix_root(fix_sqr(player.location.x - rays[i].hit.x) + fix_sqr(player.location.y - rays[i].hit.y));
        rays[i].perp_distance = fix_mul_sml(rays[i].hit_distance, rays[i].cos_factor);

        ray_direction.x += plane_step.x;
        ray_direction.y += plane_step.y;
    }

}


//    ______________________
// __/ Display minimap rays \______________________________________________________________________
void  ray_render_map(void) {

    int  player_x, player_y;

    player_x = MAP_X + fix16_to_int_m(fix_mul(player.location.x, MAP_TILE_FIX));
    player_y = MAP_Y + fix16_to_int_m(fix_mul(player.location.y, MAP_TILE_FIX));

    for (int i = 0; i < NUM_RAYS; ++i) {
        draw_line(player_x,
                  player_y,
                  MAP_X + fix16_to_int_m(fix_mul(rays[i].hit.x, MAP_TILE_FIX)),
                  MAP_Y + fix16_to_int_m(fix_mul(rays[i].hit.y, MAP_TILE_FIX)),
                  COLOUR_YELLOW
                 );
    }

}


//    _________________
// __/ Initialize rays \___________________________________________________________________________
void  ray_initialize(void) {

    fix16_t  opposite, hypotenuse, step;

    // adjacent = FIX_ONE;

    opposite = fix_trig(TAN, FOV_ANGLE / 2);
    step     = -fix_mul_sml(opposite, STEP_FACTOR);

    for (int i = 0; i < NUM_RAYS; ++i) {
        hypotenuse          = fix_root(FIX_ONE + fix_sqr(opposite));
        rays[i].cos_factor  = fix_div(FIX_ONE, hypotenuse);
        if (rays[i].cos_factor > FIX_MAX_FRAC) {    //  Must keep < 1.0 to use fix_mul_sml() elsewhere
            rays[i].cos_factor = FIX_MAX_FRAC;
        }
        opposite           += step;
    }
}

