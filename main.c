/*
    Raycasting on PicoCalc using 16.16 fixed point math

    Based on Gustavo Pezzi's course (https://pikuma.com) and Lode Vandevenne's website (https://lodev.org/cgtutor/raycasting.html)

    Version 10 : Don't draw transparent rows or columns of sprites

    By   : Geoff
    Date : Mar 2026
*/


#include  "project.h"


#define  DEBUG              //  Show frame rate
//#define  TIMING             //  Show update and render times   Must also have DEBUG active.
                            //      Both use float rather than fix16_t for simplicity

#ifdef DEBUG
    #define  FRAMES_TO_AVG  10
    #define  FRAME_FACTOR   (FRAMES_TO_AVG * 1000000.0f)    //  Clock returns 32-bit microseconds, thus 71.6 minute repeat, but debugging never lasts that long.
#endif // DEBUG

#if defined(DEBUG) && defined(TIMING)
    enum {FULL_FRAME, RAY_UPDATE, WALL_UPDATE, SPRITE_UPDATE, WAITING, WALL_RENDER, SPRITE_RENDER, TIMER_COUNT};
#else
    enum {FULL_FRAME, TIMER_COUNT};
#endif



//    __________________
// __/ Global variables \__________________________________________________________________________
extern player_t  player;

volatile bool    is_running               = true;
volatile bool    buffer_filled            = false;      //  When true core 1 copies the buffer to the LCD (core 0 waits until ALL slices are filled to set true)
                                                        //  Core 0 does updates during core 1 sending, and then renders each slice once sent
volatile bool    slice_filled[NUM_SLICES] = {false};    //  Core 1 updates this array as it completes sending each slice, allowing core 0 to render the next frame for each slice


//    _________________
// __/ Local variables \___________________________________________________________________________

#ifdef DEBUG
    bool  show_map    = false;
    int   frame_count = 0;
    int   frame_num   = 0;

    uint32_t  timers[TIMER_COUNT][FRAMES_TO_AVG+1] = {0};    //  Extra spot stores current total
#endif // DEBUG


//    ________________________
// __/ Process keyboard input \____________________________________________________________________
void  process_input(void) {

    char  key;

    if (keyboard_key_available()) {
        key = keyboard_get_key();
        key = toupper(key);
        switch (key) {
            case KEY_ESC:                                           //  End program
                is_running = false;
                break;
            case KEY_UP:                                            //  Move forwards
                player.move_speed = +player.move_speed_default;
                break;
            case KEY_DOWN:                                          //  Move backwards
                player.move_speed = -player.move_speed_default;
                break;
            case KEY_RIGHT:                                         //  Turn positive
                player.rot_speed  = +player.rot_speed_default;
                break;
            case KEY_LEFT:                                          //  Turn negative
                player.rot_speed  = -player.rot_speed_default;
                break;

            #ifdef DEBUG
                case 'M':                                           //  Toggle walls vs map
                    show_map = !show_map;
                    break;
            #endif // DEBUG

            default:
                break;
        }
    }
}


//    ___________________
// __/ Update game state \_________________________________________________________________________
void  update(void) {

    #ifdef DEBUG
        uint32_t  delta;
        #ifdef TIMING
            uint32_t  begin;
        #endif // TIMING
    #endif // DEBUG

    uint32_t         current_us;
    fix16_t          delta_frame_f;

    static uint32_t  previous_us = 0;

    current_us    = time_us_32();
    delta_frame_f = (current_us - previous_us) >> 4;            //  float_to_fix16(delta / 1048576) = (delta >> 20) << 16 = delta >> 4
                                                                //  Should divide by 1000000 for perfect delta, but close enough for player movement

    #ifdef DEBUG
        delta                              = current_us - previous_us;
        timers[FULL_FRAME][FRAMES_TO_AVG] += delta;                             //  Must do in 2 steps to avoid unsigned int problems
        timers[FULL_FRAME][FRAMES_TO_AVG] -= timers[FULL_FRAME][frame_num];     //      when delta is smaller than timers[][]
        timers[FULL_FRAME][frame_num]      = delta;
    #endif // DEBUG

    previous_us   = time_us_32();

    player_update(delta_frame_f);                               //  Small function.  Not worth timing

    #if defined(DEBUG) && defined(TIMING)
        begin = time_us_32();
            ray_update();
        delta = time_us_32() - begin;
        timers[RAY_UPDATE][FRAMES_TO_AVG] += delta;
        timers[RAY_UPDATE][FRAMES_TO_AVG] -= timers[RAY_UPDATE][frame_num];
        timers[RAY_UPDATE][frame_num]      = delta;

        begin = time_us_32();
            wall_update();
        delta = time_us_32() - begin;
        timers[WALL_UPDATE][FRAMES_TO_AVG] += delta;
        timers[WALL_UPDATE][FRAMES_TO_AVG] -= timers[WALL_UPDATE][frame_num];
        timers[WALL_UPDATE][frame_num]      = delta;

        begin = time_us_32();
            sprite_update();
        delta = time_us_32() - begin;
        timers[SPRITE_UPDATE][FRAMES_TO_AVG] += delta;
        timers[SPRITE_UPDATE][FRAMES_TO_AVG] -= timers[SPRITE_UPDATE][frame_num];
        timers[SPRITE_UPDATE][frame_num]      = delta;
    #else
        ray_update();
        wall_update();
        sprite_update();
    #endif // DEBUG & TIMING
}


//    ___________________________
// __/ Render the display buffer \_________________________________________________________________
void  render(void) {

    #if defined(DEBUG) && defined(TIMING)

        uint32_t  begin;

        uint32_t  delta_wait   = 0;
        uint32_t  delta_wall   = 0;
        uint32_t  delta_sprite = 0;

    #endif // DEBUG & TIMING

    #ifdef DEBUG
        if (show_map) {
            while (buffer_filled) {                     //  Have to wait for core 1 to finish sending before any rendering
                tight_loop_contents();
            }
            map_render();                               //  This code doesn't work with slices like the wall drawing does
            ray_render_map();
            sprite_render_map();
            player_render_map();
        } else {
            #ifdef TIMING
                for (int num = 0; num < NUM_SLICES; ++num) {
                    begin = time_us_32();
                        while (slice_filled[num]) {                 //  Have to wait for core 1 to finish sending slice[i] before rendering
                            tight_loop_contents();
                        }
                    delta_wait += time_us_32() - begin;

                    begin = time_us_32();
                        wall_render_slice(num);
                    delta_wall += time_us_32() - begin;

                    begin = time_us_32();
                        sprite_render_slice(num);
                    delta_sprite += time_us_32() - begin;
                }

                timers[WAITING][FRAMES_TO_AVG] += delta_wait;
                timers[WAITING][FRAMES_TO_AVG] -= timers[WAITING][frame_num];
                timers[WAITING][frame_num]      = delta_wait;

                timers[WALL_RENDER][FRAMES_TO_AVG] += delta_wall;
                timers[WALL_RENDER][FRAMES_TO_AVG] -= timers[WALL_RENDER][frame_num];
                timers[WALL_RENDER][frame_num]      = delta_wall;

                timers[SPRITE_RENDER][FRAMES_TO_AVG] += delta_sprite;
                timers[SPRITE_RENDER][FRAMES_TO_AVG] -= timers[SPRITE_RENDER][frame_num];
                timers[SPRITE_RENDER][frame_num]      = delta_sprite;
            #else
            for (int num = 0; num < NUM_SLICES; ++num) {
                while (slice_filled[num]) {                 //  Have to wait for core 1 to finish sending slice[i] before rendering it
                    tight_loop_contents();
                }
                wall_render_slice(num);
                sprite_render_slice(num);
            }
            #endif // TIMING
        }
    #else
        for (int num = 0; num < NUM_SLICES; ++num) {
            while (slice_filled[num]) {                 //  Have to wait for core 1 to finish sending slice[i] before rendering it
                tight_loop_contents();
            }
            wall_render_slice(num);
            sprite_render_slice(num);
        }
    #endif // DEBUG

    #ifdef DEBUG
        printf("\033[f%6d   %5.1f FPS   (%d frame avg)", frame_count, FRAME_FACTOR / timers[FULL_FRAME][FRAMES_TO_AVG], FRAMES_TO_AVG);

        #ifdef TIMING
            if (show_map) {
                printf("\n\n\033[K\n\033[K\n");
            } else {
                printf("\n\nRayU :%6.4f  WalU:%6.4f  SprU:%6.4f\n",
                    timers[RAY_UPDATE][FRAMES_TO_AVG] / FRAME_FACTOR,
                    timers[WALL_UPDATE][FRAMES_TO_AVG] / FRAME_FACTOR,
                    timers[SPRITE_UPDATE][FRAMES_TO_AVG] / FRAME_FACTOR);
                printf("Wait :%6.4f  WalR:%6.4f  SprR:%6.4f\n",
                    timers[WAITING][FRAMES_TO_AVG] / FRAME_FACTOR,
                    timers[WALL_RENDER][FRAMES_TO_AVG] / FRAME_FACTOR,
                    timers[SPRITE_RENDER][FRAMES_TO_AVG] / FRAME_FACTOR);
            }
        #endif // TIMING

        ++frame_count;
        frame_num = frame_count % FRAMES_TO_AVG;
    #endif // DEBUG

    for (int i = 0; i < NUM_SLICES; ++i) {              //  Core 1 will set these false as each slice is sent
        slice_filled[i] = true;
    }
    buffer_filled = true;                               //  Core 1 monitors this value to know when it's safe to start sending, and sets it false when finished
}


//    ______
// __/ Main \______________________________________________________________________________________
int  main(void) {

    stdio_init_all();
    picocalc_init();                                    //  Initialize the PicoCalc drivers (lcd, keyboard, etc)

    dual_initialize();                                  //  Get core 1 initialized

    fix_trig_init();                                    //  Fill the trig lookup table
    draw_initialize();                                  //  Create window buffer, clear screen

    player_initialize();                                //  Player location, direction, etc
    wall_initialize();                                  //  Some defaults set
    ray_initialize();                                   //  Ditto

    while (is_running) {
        process_input();
        update();
        render();
    }

    draw_cleanup();                                     //  Destroy the frame_buffer
    sb_write_power_off_delay(0);                        //  Turn off
}
