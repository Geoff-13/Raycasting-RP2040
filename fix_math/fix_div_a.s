
@   Divide fix16_t values

/*
    fix_div from fix_div.c is faster for general use
    Still used by fix_sin assembly routine

    By   : Geoff
    Date : Feb 2026

    Input   : R0 = a, R1 = b
    Output  : R0 = a / b
    Clobber : R2 thru R7

    R0  : Result          (a input, moved to Source)
    R1  : Divisor         (b input)
    R2  : Source          (a input, will be bit shifted into Scratch)
    R3  : Scratch
    R4  : Subtract Result
    R5  : Zero            (needed for ADCS)
    R6  : Loop Counter
    R7  : Result Sign

*/


.section  .time_critical, "ax", %progbits     @  Force into SRAM for faster execution
.syntax	  unified
.cpu      cortex-m0plus
.align    4
.thumb_func


.global   fix_div_a

fix_div_a:
    PUSH    {R4-R7, LR}             @                       Save the registers

    LSRS    R3, R0, #31             @  R3 = R0 >> 31        Sign of a (temporary)
    CMP     R3, #0
    BEQ     a_pos

    NEGS    R0, R0                  @  R0 = -R0             abs(a)
a_pos:
    MOVS    R2, R0                  @  R2 = R0              Source is now abs(a)

    LSRS    R7, R1, #31             @  R7 = R1 >> 31        Sign of b
    CMP     R7, #0
    BEQ     b_pos

    NEGS    R1, R1                  @  R1 = -R1             abs(b)
b_pos:
    EORS    R7, R7, R3              @  R7 = XOR(R7, R3)     Sign of result

overflow_check:
    LSRS    R3, R2, #15             @  R3 = R2 >> 15        High 17 bits of a in Scratch
    SUBS    R4, R3, R1              @  R4 = R3 - R1         Trial subtract
    BCS     overflow                @                       The division would overflow if this is true

initialize:
    LSLS    R2, R2, #17             @  R2 = R2 << 17        Low 15 bits of a remain in Source

    EORS    R0, R0, R0              @  R0 = 0               Will be result
    EORS    R5, R5, R5              @  R5 = 0               Zero (for ADCS below)
    MOVS    R6, #31                 @  R6 = 31              Loop countdown value = (32 bits * 1.5) - 17 bits (also see spreadsheet)

loop:
    LSLS    R0, R0, #1              @                       Shift result left to make room for next bit

    LSLS    R3, R3, #1              @                       Shift the scratch space to make room for the next bit
    LSLS    R2, R2, #1              @                       Shift the source to move top bit into carry
    ADCS    R3, R3, R5              @  R3 = R3 + 0 + C      Move carry bit into the scratch space

    SUBS    R4, R3, R1              @  R4 = R3 - R1         Trial subtract
    BCC     next                    @                       If carry needed then didn't succeed

    MOVS    R3, R4                  @  R3 = R4              Update scratch space
    ADDS    R0, R0, #1              @  R0 = R0 + 1          There's a zero in the last bit from the LSLS above

next:
    SUBS    R6, R6, #1              @  R6 = R6 - 1          Decrement loop counter
    BNE     loop                    @                       Jump to loop start if not zero

    LSRS    R4, R0, #31             @  R4 = R0 >> 31        Result top bit
    CMP     R4, #0                  @                       If zero, no overflow
    BEQ     sign

overflow:
    LDR     R0, maxfix              @  R0 = FIX_MAX         Result = overflow value

sign:
    CMP     R7, #0                  @                       Check if result should be negative
    BEQ     exit

    NEGS    R0, R0                  @  R0 = -R0

exit:
    POP     {R4-R7, PC}             @                       Restore registers, and return


.align 4
maxfix:    .word   0x7FFFFFFF       @                       Special value to indicate an overflow in math subroutines

