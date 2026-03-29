
@   Absolute fix16_t value

/*
    By   : Geoff
    Date : Feb 2026

    Input   : R0 = a
    Output  : R0 = abs(a)
    Clobber : none

    R0 : Result     (a input)
*/


.section  .time_critical, "ax", %progbits     @  Force into SRAM for faster execution
.syntax	  unified
.cpu      cortex-m0plus
.align    4
.thumb_func


.global fix_abs

fix_abs:
    CMP     R0, #0
    BPL     exit_abs                @                       exit if already positive

    NEGS    R0, R0                  @  R0 = -R0             abs(a)
exit_abs:
    BX      LR

