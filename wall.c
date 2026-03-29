/*
    Raycasting on PicoCalc using 16.16 fixed point math

    Functions related to the walls

    By   : Geoff
    Date : Mar 2026
    Ver  : 10
*/


#include  "project.h"



//    __________________
// __/ Global variables \__________________________________________________________________________
extern ray_t      rays[NUM_RAYS];
extern texture_t  textures[NUM_TEXTURES];
extern col565_t   *window_buffer;                   //  From drawing.c

fix16_t  proj_plane_distance;


//    _________________
// __/ Local variables \___________________________________________________________________________
static strip_t  wall_strip[NUM_RAYS];


// ************************************************************************************************
// **********     LOCAL FUNCTIONS     *************************************************************
// ************************************************************************************************



// ************************************************************************************************
// **********     PUBLIC FUNCTIONS     ************************************************************
// ************************************************************************************************



//    ______________
// __/ Update walls \______________________________________________________________________________
void  wall_update(void) {

    int  wall_height;

    for (int col = 0; col < NUM_RAYS; ++col) {
        wall_height = fix16_to_int_m(fix_div(proj_plane_distance, rays[col].perp_distance));

        wall_strip[col].wall_top    = (WINDOW_HEIGHT - wall_height) / 2;
        wall_strip[col].wall_bottom = wall_strip[col].wall_top + (wall_height - 1);

        if (wall_height < WINDOW_HEIGHT) {
            wall_strip[col].plot_top    = wall_strip[col].wall_top;
            wall_strip[col].plot_bottom = wall_strip[col].wall_bottom;
        } else {
            wall_strip[col].plot_top    = 0;
            wall_strip[col].plot_bottom = WINDOW_HEIGHT - 1;
        }

        wall_strip[col].tex_col  = fix16_to_int_m(fix_mul(rays[col].texture_offset, TEX_SIZE_FIX));
        wall_strip[col].tex_step = fix_div(TEX_SIZE_FIX, int_to_fix16_m(wall_height - 1)) - 1;      //  Reduce by 1/65536 so repeated additions don't exceed texture size
        wall_strip[col].tex_row  = fix_mul(wall_strip[col].tex_step, int_to_fix16_m(wall_strip[col].plot_top - wall_strip[col].wall_top));
    }
}


//    ___________________
// __/ Render wall slice \_________________________________________________________________________
void  wall_render_slice(int i) {

    int  slice_top, slice_bottom;
    int  floor_top, ceiling_bottom;

    slice_top    = i * SLICE_HEIGHT;
    slice_bottom = slice_top + SLICE_HEIGHT - 1;

    for (int col = 0; col < NUM_RAYS; ++col) {
        if (wall_strip[col].wall_top > slice_top) {                         //  Ceiling is visible in this strip
            ceiling_bottom = MIN_m(wall_strip[col].wall_top - 1, slice_bottom);
            draw_vert_line(col, slice_top, ceiling_bottom, COLOUR_GREY_DARK);
        }

        if (wall_strip[col].wall_bottom < slice_bottom) {                   //  Floor is visible in this strip
            floor_top = MAX_m(wall_strip[col].wall_bottom + 1, slice_top);
            draw_vert_line(col, floor_top, slice_bottom, COLOUR_GREY);
        }

        if (slice_bottom >= wall_strip[col].plot_top  &&  slice_top <= wall_strip[col].plot_bottom) {     //  Wall is visible in this strip
            for (int row = MAX_m(wall_strip[col].plot_top, slice_top); row <= MIN_m(wall_strip[col].plot_bottom, slice_bottom); ++row) {
                window_buffer[col + row * WINDOW_WIDTH] = textures[rays[col].texture_number].texels[wall_strip[col].tex_col + fix16_to_int_m(wall_strip[col].tex_row) * TEXTURE_SIZE];
                wall_strip[col].tex_row += wall_strip[col].tex_step;
            }
        }
    }
}


//    ____________
// __/ Initialize \________________________________________________________________________________
void  wall_initialize(void) {

    proj_plane_distance =  fix_div(int_to_fix16_m(WINDOW_WIDTH / 2), fix_trig(TAN, FOV_ANGLE / 2));
}

