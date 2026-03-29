/*
    Fixed point 16.16 math functions and macros

    IMPORTANT : Functions use degrees rather than radians for easy lookup table referencing

    IMPORTANT : Angles must be limited by user from 0.0 to 359.999985 degrees

    By   : Geoff
    Date : Feb 2026
*/

#pragma once


//    __________
// __/ Includes \__________________________________________________________________________________
#include  <stdio.h>
#include  <stdlib.h>

#include  "drivers/drivers.h"
#include  "pico/divider.h"



//    _________
// __/ Typedef \___________________________________________________________________________________
typedef int32_t  fix16_t;                  //  Used as Q16.16 fixed point numbers

typedef enum {          //  trig_t
    SIN, TAN, COS           //  DO NOT CHANGE.  Required  by fix_trig.c
} trig_t;


//    ________________
// __/ fix16_t macros \____________________________________________________________________________
#define  fix16_to_int_m(a)     ((a) >> 16)
#define  int_to_fix16_m(a)     ((a) << 16)

#define  fix16_to_float_m(a)   ((int32_t)(a) / 65536.0f)
#define  float_to_fix16_m(a)   ((int32_t)(((a) * 65536.0f) + (((a) < 0.0f) ? -0.5f : 0.5f)))

#define  fix16_to_double_m(a)  ((int32_t)(a) / 65536.0)
#define  double_to_fix16_m(a)  ((int32_t)(((a) * 65536.0) + (((a) < 0.0) ? -0.5 : 0.5)))

#define  fix_int_part_m(a)     ((a) & 0xFFFF0000)
#define  fix_frac_part_m(a)    ((a) & 0xFFFF)


//    _________
// __/ Defines \___________________________________________________________________________________
#define  PI_FIX         0x0003243F
#define  ANG_0          int_to_fix16_m(0)
#define  ANG_60         int_to_fix16_m(60)
#define  ANG_90         int_to_fix16_m(90)
#define  ANG_180        int_to_fix16_m(180)
#define  ANG_270        int_to_fix16_m(270)
#define  ANG_360        int_to_fix16_m(360)

#define  FIX_ONE        0x00010000          //       1.0
#define  FIX_MAX        0x7FFFFFFF          //   32767.999985
#define  FIX_MAX_FRAC   0x0000FFFF          //       0.999985


//    __________
// __/ Assembly \__________________________________________________________________________________
fix16_t  fix_abs            (fix16_t a);
fix16_t  fix_div_a          (fix16_t a, fix16_t b);         //  fix_div is faster.  Still used by fix_sin()
fix16_t  fix_mul            (fix16_t a, fix16_t b);
fix16_t  fix_mul_sml        (fix16_t a, fix16_t b);         //  abs(b) < 1.0   NO CHECKING !!
fix16_t  fix_root           (fix16_t a);
fix16_t  fix_sin            (fix16_t a);                    //  0.0 <= a <= 90.0 degrees
fix16_t  fix_sqr            (fix16_t a);


//    ____________
// __/ fix_trig.c \________________________________________________________________________________
void     fix_trig_init      (void);                         //  Fill the trig lookup table

fix16_t  fix_trig           (trig_t type, fix16_t angle);   //  Angle in degrees
fix16_t  fix_tan_from_cos   (fix16_t value);                //  Weird function for raycasting.  Only for 0.0 to 89.9 degrees


//    ____________
// __/ fiv_div.c \________________________________________________________________________________
fix16_t  fix_div            (fix16_t a, fix16_t b);

