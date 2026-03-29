
@   Sin of fix16_t angle (0.0 <= angle <= 90.0)

/*
    By   : Geoff
    Date : Mar 2026

    Input   : R0 = a
    Output  : R0 = sin(a)
    Clobber : R1 thru R5

    R0  : Result        (a input)
    R1  : b             (for fix_mul and fix_div)
    R2  :
    R3  :
    R4  : Temp          (preserved  by fix_mul and fix_div)
    R5  : a^2           (ditto)

*/


.section  .time_critical, "ax", %progbits     @  Force into SRAM for faster execution
.syntax	  unified
.cpu      cortex-m0plus
.align    4
.thumb_func


.global  fix_sin

fix_sin:
    PUSH    {R4-R5, LR}             @                       Save the registers

    LDR     R1, pi_fix              @  R1 = pi
    BL      fix_mul                 @  R0 = R0 * R1         a * pi
    LDR     R1, f_180               @  R1 = 180.0
    BL      fix_div_a               @  R0 = R0 / R1         a = a * pi / 180

    MOVS    R4, R0                  @  R4 = R0              temp = a

    BL      fix_sqr                 @  R0 = R0 * R0         a * a
    MOVS    R5, R0                  @  R6 = R0              a^2

    MOVS    R0, R4                  @  R0 = R4              a

    MOVS    R1, R5                  @  R1 = R5              a^2
    BL      fix_mul                 @  R0 = R0 * R1         a^3 = a * a^2
    LDR     R1, f_6                 @  R1 = 6.0
    BL      fix_div_a               @  R0 = R0 / R1         a^3 / 3!
    SUBS    R4, R4, R0              @  R4 = R4 + R0         temp = a - a^3/3!

    MOVS    R1, R5                  @  R1 = R5              a^2
    BL      fix_mul                 @  R0 = R0 * R1         a^5 = a^3 * a^2
    LDR     R1, f_20                @  R1 = 20.0
    BL      fix_div_a               @  R0 = R0 / R1         a^5 / 5!
    ADDS    R4, R4, R0              @  R4 = R4 + R0         temp = a - a^3/3! + a^5/5!

    MOVS    R1, R5                  @  R1 = R5              a^2
    BL      fix_mul                 @  R0 = R0 * R1         a^7 = a^5 * a^2
    LDR     R1, f_42                @  R1 = 42.0
    BL      fix_div_a               @  R0 = R0 / R1         a^7 / 7!
    SUBS    R4, R4, R0              @  R4 = R4 - R0         temp = a - a^3/3! + a^5/5! - a^7/7!

    MOVS    R0, R4                  @  R0 = R4              result = temp
    POP     {R4-R5, PC}             @                       Restore registers, and return


.align 4
pi_fix:     .word   0x0003243F      @                       Pi in fix16_t
f_6:        .word   0x00060000      @                         6.0 in fix_16t
f_20:       .word   0x00140000      @                        20.0 in fix_16t
f_42:       .word   0x002A0000      @                        42.0 in fix_16t
f_180:      .word   0x00B40000      @                       180.0 in fix_16t

