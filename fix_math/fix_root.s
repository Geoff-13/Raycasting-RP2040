
@   Square root of a fix16_t value using Christophe Meessen (1993) method

/*
    By   : Geoff
    Date : Feb 2026

    Input   : R0 = a
    Output  : R0 = sqrt(a)
    Clobber : R1 thru R4

    R0  : q                 (a input, moved to r)
    R1  : r
    R2  : t
    R3  : b
    R4  : iterations

*/


.section  .time_critical, "ax", %progbits     @  Force into SRAM for faster execution
.syntax	  unified
.cpu      cortex-m0plus
.align    4
.thumb_func


.global   fix_root


fix_root:
    PUSH    {R4, LR}                @                       Save the registers
    MOVS    R1, R0                  @  R1 = R0              r = a
    EORS    R0, R0, R0              @  R0 = 0               q = 0
    MOVS    R3, #1                  @  R3 = 1               b = 1
    LSLS    R3, R3, #30             @  R3 = R3 << 30        b = 0x40000000
    MOVS    R4, #24                 @  r4 = 24

loop_f:
    ADDS    R2, R0, R3              @  R2 = R2 + R3         t = q + b
    CMP     R1, R2                  @  R1 >= R2             r >= t
    BCC     cont_f

    SUBS    R1, R1, R2              @  R1 = R1 - R2         r = r - t
    ADDS    R0, R2, R3              @  R0 = R0 + R3         q = t + b

cont_f:
    LSLS    R1, R1, #1              @  R1 = R1 << 1         r = r << 1
    LSRS    R3, R3, #1              @  R3 = R3 >> 1         b = b >> 1
    SUBS    R4, R4, #1              @  R4 = R4 - 1
    CMP     R4, #0                  @  R4 == 0?             Check if iterations complete
    BNE     loop_f

exit_f:
    LSRS    R0, R0, #8              @  R0 = R0 >> 8         q = q >> 8
    POP     {R4, PC}                @                       Restore registers and return


/*
    https://github.com/chmike/fpsqrt

    https://groups.google.com/forum/?hl=fr%05aacf5997b615c37&fromgroups#!topic/comp.lang.c/IpwKbw0MAxw/discussion

    fix16_t  fix_root_c(fix16_t v) {
        uint32_t  t, q, b, r;

        r = (int32_t)v;
        q = 0;
        b = 0x40000000UL;

        while (b != 0x40) {
            t = q + b;
            if( r >= t ) {
                r -= t;
                q = t + b; // equivalent to q += 2*b
            }
            r <<= 1;
            b >>= 1;
        }
        q >>= 8;
        return q;
    }
*/
