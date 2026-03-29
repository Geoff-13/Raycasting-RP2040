
@   Square a fix16_t value

/*
    By   : Geoff
    Date : Feb 2026

    Input   : R0 = a
    Output  : R0 = a * a
    Clobber : R1 & R2

    R0  : Result        (a input, moved to A upper and A lower)
    R1  : A upper
    R2  : A lower

*/


.section  .time_critical, "ax", %progbits     @  Force into SRAM for faster execution
.syntax	  unified
.cpu      cortex-m0plus
.align    4
.thumb_func


.global   fix_sqr

fix_sqr:
    CMP     R0, #0                  @                       Check if a is already positive
    BPL     a_pos

    NEGS    R0, R0                  @  R0 = -R0             abs(a)

a_pos:
    LSRS    R1, R0, #16             @  R1 = R0 >> 16        a upper
    UXTH    R2, R0                  @  R2 = AND(R0, FFFF)   a lower

    MOVS    R0, R2                  @  R0 = R2              a lower
    MULS    R0, R0, R2              @  R0 = R0 * R2         a lower * a lower
    LSRS    R0, R0, #16             @  R0 = R0 >> 16        Discard lower 16 bits

    MULS    R2, R2, R1              @  R2 = R2 * R1         a lower * a upper (R2 can be reused at this point)
    ADDS    R0, R0, R2              @  R0 = R0 + R2         Add to result
    ADDS    R0, R0, R2              @  R0 = R0 + R2         Add to result again

    MULS    R1, R1, R1              @  R1 = R1 * R1         a upper * a upper
    LSLS    R1, R1, #16             @  R1 = R1 << 16        Shift up to align properly
    ADDS    R0, R0, R1              @  R0 = R0 + R1         Result

    BX      LR                      @                       Return

