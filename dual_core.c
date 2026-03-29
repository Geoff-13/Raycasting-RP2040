/*
    Raycasting on PicoCalc using 16.16 fixed point math

    Functions that control the second core

    By   : Geoff
    Date : Mar 2026
    Ver  : 10
*/


#include  "project.h"


//    __________________
// __/ Global variables \__________________________________________________________________________
extern volatile bool  is_running;                       //  From main.c
extern volatile bool  buffer_filled;                    //  Ditto
extern volatile bool  slice_filled[NUM_SLICES];         //  Ditto


//    _________________
// __/ Local variables \___________________________________________________________________________



// ************************************************************************************************
// **********     LOCAL FUNCTIONS     *************************************************************
// ************************************************************************************************



//       _______________
// _____/ Core 1 main() \__________________________________________________________________________
static void  dual_core_1_main(void) {

    while (is_running) {
        if (buffer_filled) {                            //  Only start sending once all slices are filled
            for (int i = 0; i < NUM_SLICES; ++i) {
                draw_buffer_slice(i);
                slice_filled[i] = false;                //  Let core 0 know core 1 is done with this slice
            }
            buffer_filled = false;
        }
    }
}



// ************************************************************************************************
// **********     GLOBAL FUNCTIONS     ************************************************************
// ************************************************************************************************



//       _______________
// _____/ Core 1 launch \__________________________________________________________________________
void  dual_initialize(void) {

    multicore_reset_core1();                            //  Not strictly necessary as the PicoCalc just turned on
    multicore_launch_core1(dual_core_1_main);
}


