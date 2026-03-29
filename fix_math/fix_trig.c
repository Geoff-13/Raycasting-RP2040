/*
    Trig functions for fix16_t values using lookup tables

    IMPORTANT : Functions use degrees rather than radians for easy lookup table referencing

    IMPORTANT : Angles must be limited by user from 0.0 to 359.999985 degrees

    By   : Geoff
    Date : Feb 2026
*/


#include  "fix_math.h"

/*
        TRIG_SPEED

        When defined    : Large lookup table (4.23 kb RAM), and smaller, simpler subroutines

        When undefined  : Smaller table (0.71 kb RAM), larger (0.50 kb ROM) code size, slightly more complicated subroutine (negligible speed diff in raycasting)
*/

#define TRIG_SPEED


//    __________________
// __/ Global variables \__________________________________________________________________________


//    _________________
// __/ Local variables \___________________________________________________________________________
#ifdef TRIG_SPEED
    static fix16_t  values[3][361];     //  Room for SIN, COS and TAN (not  in that order)
#else
    static fix16_t  values[2][91];      //  Room for SIN and TAN
#endif // TRIG_SPEED


// ************************************************************************************************
// **********     LOCAL FUNCTIONS     *************************************************************
// ************************************************************************************************



// ************************************************************************************************
// **********     PUBLIC FUNCTIONS     ************************************************************
// ************************************************************************************************



//    _____________________
// __/ Return tan from cos \_______________________________________________________________________
fix16_t  fix_tan_from_cos(fix16_t value) {      //  Weird function for raycasting.  Only for 0.0 to 89.9 degrees, which is all raycasting needs

    fix16_t  frac, angle;

    int      deg = 0;

    #ifdef TRIG_SPEED
        while (values[COS][deg] > value) {
            ++deg;
        }
    #else
        while (values[SIN][90-deg] > value) {
            ++deg;
        }
    #endif // TRIG_SPEED

    frac  = fix_div(values[COS][deg-1] - value, values[COS][deg-1] - values[COS][deg]);
    angle = int_to_fix16_m(deg-1) + frac;

    return fix_trig(TAN, angle);
}


//    _______________________
// __/ Return sin cos or tan \_____________________________________________________________________
fix16_t  fix_trig(trig_t type, fix16_t angle) {

    int      deg;
    fix16_t  frac, value, next_value;

    #ifdef TRIG_SPEED

        deg   = fix16_to_int_m(angle);              //  Index into LUT
        frac  = fix_frac_part_m(angle);             //  For interpolation

        value      = values[type][deg];
        next_value = values[type][deg+1];

        if (type == TAN) {                          //   Need to account for TAN flipping sign at 90 and 270
            if (deg == 90  ||  deg == 270) {
                value = -value;
            }
        }

        return value + fix_mul_sml(next_value - value, frac);

    #else

        deg      = fix16_to_int_m(angle);              //  Index into LUT
        frac     = fix_frac_part_m(angle);             //  For interpolation

        switch (type) {
            case SIN:
                if (deg < 90) {
                    value      =  values[SIN][deg];
                    next_value =  values[SIN][deg+1];
                } else if (deg < 180) {
                    value      =  values[SIN][180-deg];
                    next_value =  values[SIN][180-deg-1];
                } else if (deg < 270) {
                    value      = -values[SIN][deg-180];
                    next_value = -values[SIN][deg-180+1];
                } else {
                    value      = -values[SIN][360-deg];
                    next_value = -values[SIN][360-deg-1];
                };
                break;

            case COS:
                if (deg < 90) {
                    value      =  values[SIN][90-deg];
                    next_value =  values[SIN][90-deg-1];
                } else if (deg < 180) {
                    value      = -values[SIN][deg-90];
                    next_value = -values[SIN][deg-90+1];
                } else if (deg < 270) {
                    value      = -values[SIN][270-deg];
                    next_value = -values[SIN][270-deg-1];
                } else {
                    value      =  values[SIN][deg-270];
                    next_value =  values[SIN][deg-270+1];
                };
                break;

            case TAN:
                if (deg < 90) {
                    value      =  values[TAN][deg];
                    next_value =  values[TAN][deg+1];
                } else if (deg < 180) {
                    value      = -values[TAN][180-deg];
                    next_value = -values[TAN][180-deg-1];
                } else if (deg < 270) {
                    value      =  values[TAN][deg-180];
                    next_value =  values[TAN][deg-180+1];
                } else {
                    value      = -values[TAN][360-deg];
                    next_value = -values[TAN][360-deg-1];
                };
                break;

            default:
                next_value = 0;         //  Will never get here
                value      = 0;         //  Just to keep the compiler happy
                break;
        }

        return value + fix_mul_sml(next_value - value, frac);

    #endif // TRIG_SPEED
}


//    ____________________
// __/ Initialize fix16_t \________________________________________________________________________
void  fix_trig_init(void) {

    //  Use a 4 term Taylor series to find SIN from 0 to 90 degrees, and create remainder from this
    //  Due to this short series, sin(90) = 0.999863 which is great because can then use fix_mul_sml for SIN and COS multiplies

    #ifdef TRIG_SPEED

        //  Create table with 360 degrees of values for simple lookup
        fix16_t  sin_x, tan_x;

        for (int deg = 0; deg <= 90; ++deg) {
            sin_x = fix_sin(int_to_fix16_m(deg));

            values[SIN][deg]       =  sin_x;
            values[SIN][180 - deg] =  sin_x;
            values[SIN][180 + deg] = -sin_x;
            values[SIN][360 - deg] = -sin_x;

            values[COS][ 90 - deg] =  sin_x;
            values[COS][ 90 + deg] = -sin_x;
            values[COS][270 - deg] = -sin_x;
            values[COS][270 + deg] =  sin_x;
        }

        for (int deg = 0; deg < 90; ++deg) {                //  Don't do TAN 90 to avoid divide by 0
            tan_x = fix_div(values[SIN][deg], values[COS][deg]);

            values[TAN][deg]       =  tan_x;
            values[TAN][180 - deg] =  tan_x;
            values[TAN][180 + deg] = -tan_x;
            values[TAN][360 - deg] = -tan_x;
        }

        values[TAN][90]  = FIX_MAX;                         //  However TAN 90 and 270 still need values
        values[TAN][270] = FIX_MAX;

    #else

        //  Create table with 90 degrees of values, and extraplate(?) the other 270 degrees when fix_trig() called
        //  Don't need to store COS values since cos(theta) = sin(theta+90)

        for (int deg = 0; deg <= 90; ++deg) {
            values[SIN][deg]      =  fix_sin(int_to_fix16_m(deg));
        }

        for (int deg = 0; deg < 90; ++deg) {                //  Don't do TAN 90 to avoid divide by 0
            values[TAN][deg] = fix_div(values[SIN][deg], values[SIN][90 - deg]);
        }

        values[TAN][90]  = FIX_MAX;                         //  However TAN 90 still need value

    #endif // TRIG_SPEED
}

