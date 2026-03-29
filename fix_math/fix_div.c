/*
    Division for fix16_t values using hardware divider

    By   : Geoff
    Date : Mar 2026
*/


#include  "fix_math.h"



fix16_t  __no_inline_not_in_flash_func(fix_div)(fix16_t a, fix16_t b) {

    uint64_t  a_big, b_big, c_big;

    a_big = ((uint64_t)a) << 16;
    b_big = (uint64_t)b;
    c_big = div_s64s64(a_big, b_big);

    return (fix16_t)c_big;
}
