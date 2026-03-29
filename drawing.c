/*
    Raycasting on PicoCalc using 16.16 fixed point math

    Functions that draw and display the window_buffer

    By   : Geoff
    Date : Mar 2026
    Ver  : 10
*/


#include  "project.h"


//    __________________
// __/ Global variables \__________________________________________________________________________
col565_t  *window_buffer         = NULL;


//    _________________
// __/ Local variables \___________________________________________________________________________



// ************************************************************************************************
// **********     LOCAL FUNCTIONS     *************************************************************
// ************************************************************************************************



// ************************************************************************************************
// **********     GLOBAL FUNCTIONS     ************************************************************
// ************************************************************************************************



//    ______________________
// __/ Line using Bresenham \______________________________________________________________________
void  draw_line(int x0, int y0, int x1, int y1, col565_t colour) {

    int  dx, dy;
    int  sx, sy;
    int  err, e2;

    dx =  abs(x1 - x0);
    dy = -abs(y1 - y0);

    sx = (x0 < x1) ? 1 : -1;
    sy = (y0 < y1) ? 1 : -1;

    err = dx + dy;

    while (true) {
        window_buffer[x0 + y0 * WINDOW_WIDTH] = colour;      //  Draw next pixel
        e2 = 2 * err;
        if (x0 == x1 && y0 == y1) {
            break;
        }
        if (e2 >= dy) {
            if (x0 == x1) {
                break;
            }
            err += dy;
            x0  += sx;
        }
        if (e2 <= dx) {
            if (y0 == y1) {
                break;
            }
            err += dx;
            y0  += sy;
        }
    }
}



//    _______________
// __/ Vertical line \_____________________________________________________________________________
void  draw_vert_line(int col, int top, int bottom, col565_t colour) {

    col565_t  *pixel = &window_buffer[col + top * WINDOW_WIDTH];

    for (int row = top; row <= bottom; ++row) {
        *pixel  = colour;
        pixel  += WINDOW_WIDTH;
    }
}



//    _____________
// __/ Filled rect \_______________________________________________________________________________
void  draw_rect_filled(int x, int y, int width, int height, col565_t colour) {

    col565_t  pixels[WINDOW_WIDTH];

    for (int i = 0; i < width; ++i) {
        pixels[i] = colour;
    }

    for (int row = y; row < y + height; ++row) {
        memcpy(&window_buffer[x + row * WINDOW_WIDTH], &pixels[0], sizeof(col565_t) * width);   //  Save in the window_buffer
    }
}


//    ______________
// __/ Clear window \______________________________________________________________________________
void  draw_clear_buffer(void) {

    memset(window_buffer, 0, sizeof(col565_t) * WINDOW_WIDTH * WINDOW_HEIGHT);
}


//    _______________________
// __/ Display window buffer \_____________________________________________________________________
void  draw_window_buffer(void) {

    lcd_blit_rect(window_buffer, 0, WINDOW_TOP, WINDOW_WIDTH, WINDOW_HEIGHT);
}



//    ______________________
// __/ Display buffer slice \______________________________________________________________________
void  draw_buffer_slice(int i) {

    lcd_blit_rect(&window_buffer[i * SLICE_HEIGHT * WINDOW_WIDTH], 0, WINDOW_TOP + i * SLICE_HEIGHT, WINDOW_WIDTH, SLICE_HEIGHT);
}



//    ____________
// __/ Initialize \________________________________________________________________________________
void  draw_initialize(void) {

    window_buffer = calloc(WINDOW_WIDTH * WINDOW_HEIGHT, sizeof(col565_t));     //  Allocate and clear window_buffer

    lcd_enable_cursor(false);
    lcd_clear_screen();                                 //  Clear entire screen, not just the smaller window
}


//    _________
// __/ Cleanup \___________________________________________________________________________________
void  draw_cleanup(void) {

    free(window_buffer);
    window_buffer = NULL;
}

