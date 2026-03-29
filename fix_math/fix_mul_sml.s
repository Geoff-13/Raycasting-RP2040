
@   Multiply fix16_t values, where abs(b) < 1.0

/*
    *****  WARNING: Assumes user limits abs(b) < 1.0   No checks made!  *****

    By   : Geoff
    Date : Feb 2026

    Input   : R0 = a, R1 = b
    Output  : R0 = a * b
    Clobber : R2 thru R3

    R0  : Result        (a input, a lower, a lower * b lower)
    R1  : B lower       (b input)
    R2  : A upper       (a upper * b lower)
    R3  : Result Sign

    *****  WARNING: Assumes user limits abs(b) < 1.0   No checks made!  *****

*/


.section  .time_critical, "ax", %progbits     @  Force into SRAM for faster execution
.syntax	  unified
.cpu      cortex-m0plus
.align    4
.thumb_func


.global   fix_mul_sml

fix_mul_sml:
    LSRS    R2, R0, #31             @  R2 = R0 >> 31        Sign of a
    CMP     R2, #0
    BEQ     a_pos

    NEGS    R0, R0                  @  R0 = -R0             abs(a)
a_pos:
    LSRS    R3, R1, #31             @  R4 = R1 >> 31        Sign of b
    CMP     R3, #0
    BEQ     b_pos

    NEGS    R1, R1                  @  R1 = -R1             abs(b)
b_pos:
    EORS    R3, R3, R2              @  R3 = XOR(R3, R2)     Sign of the result

split:
    UXTH    R1, R1                  @  R1 = AND(R1, FFFF)   b lower

    LSRS    R2, R0, #16             @  R2 = R0 >> 16        a upper
    UXTH    R0, R0                  @  R0 = AND(R0, FFFF)   a lower

multiply:
    MULS    R0, R0, R1              @  R0 = R0 * R1         a lower * b lower
    LSRS    R0, R0, #16             @  R0 = R0 >> 16        Discard lower 16 bits

    MULS    R2, R2, R1              @  R2 = R2 * R1         a upper * b lower
    ADDS    R0, R0, R2              @  R0 = R0 + R2         add the intermediate values

sign:
    CMP     R3, #0                  @                       Check if result should be negative
    BEQ     exit

    NEGS    R0, R0                  @  R0 = -R0

exit:
    BX      LR                      @                       Return

