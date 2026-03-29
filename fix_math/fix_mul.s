
@   Multiply fix16_t values

/*
    By   : Geoff
    Date : Feb 2026

    Input   : R0 = a, R1 = b
    Output  : R0 = a * b
    Clobber : R2 thru R5

    R0  : Result        (a input, moved to A upper and A lower)
    R1  : A upper       (b input, moved to B upper and B lower)
    R2  : A lower       (reused as al * bu)
    R3  : B upper       (reused as bu * au)
    R4  : B lower       (reused as bl * au)
    R5  : Result Sign

*/


.section  .time_critical, "ax", %progbits     @  Force into SRAM for faster execution
.syntax	  unified
.cpu      cortex-m0plus
.align    4
.thumb_func


.global   fix_mul

fix_mul:
    PUSH    {R4-R5, LR}             @                       Save the registers
    LSRS    R2, R0, #31             @  R2 = R0 >> 31        Sign of a
    CMP     R2, #0
    BEQ     a_pos

    NEGS    R0, R0                  @  R0 = -R0             abs(a)
a_pos:
    LSRS    R5, R1, #31             @  R5 = R1 >> 31        Sign of b
    CMP     R5, #0
    BEQ     b_pos

    NEGS    R1, R1                  @  R1 = -R1             abs(b)
b_pos:
    EORS    R5, R5, R2              @  R5 = XOR(R5, R2)     Sign of the result

split:
    LSRS    R3, R1, #16             @  R3 = R1 >> 16        b upper
    UXTH    R4, R1                  @  R4 = AND(R1, FFFF)   b lower

    LSRS    R1, R0, #16             @  R1 = R0 >> 16        a upper (OK to overwrite incoming b (R1) as it's now split into R3 and R4)
    UXTH    R2, R0                  @  R2 = AND(R0, FFFF)   a lower

multiply:
    MOVS    R0, R4                  @  R0 = R4              b lower
    MULS    R0, R0, R2              @  R0 = R0 * R2         b lower * a lower
    LSRS    R0, R0, #16             @  R0 = R0 >> 16        Discard lower 16 bits

    MULS    R4, R4, R1              @  R4 = R4 * R1         b lower * a upper       (reuse R4)
    ADDS    R0, R0, R4              @  R0 = R0 + R4         Add to result

    MULS    R2, R2, R3              @  R2 = R2 * R3         a lower * b upper       (reuse R2)
    ADDS    R0, R0, R2              @  R0 = R0 + R2         Add to result

    MULS    R3, R3, R1              @  R3 = R3 * R1         b upper * a upper       (reuse R3)
overflow_check:
    LSRS    R4, R3, #15             @  R4 = R3 >> 15        These bits should be 0 if there's no overflow (reuse R4)
    CMP     R4, #0
    BNE     overflow

    LSLS    R3, R3, #16             @  R3 = R3 << 16        Shift up to align properly
    ADDS    R0, R0, R3              @  R0 = R0 + R3         Add to result
    LSRS    R4, R0, #31             @  R4 = R0 >> 31        Sign of result
    CMP     R4, #0                  @                       Should be if there's no overflow
    BEQ     sign

overflow:
    LDR     R0, maxfix              @  R0 = FIX_MAX         Result = overflow value

sign:
    CMP     R5, #0                  @                       Check if result should be negative
    BEQ     exit

    NEGS    R0, R0                  @  R0 = -R0

exit:
    POP     {R4-R5, PC}             @                       Restore registers, and return


.align 4
maxfix:    .word   0x7FFFFFFF       @                       Special value to indicate an overflow in math subroutines

