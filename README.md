# Raycasting for the PicoCalc RP2040

Welcome to my raycasting demo for the PicoCalc RP2040.  Obviously this an homage to the great Wolfenstein 3D from my younger years.

## Instructions

Use the 4 arrow keys to navigate.  That's all there is!

If compiling from my source there are 2 important #define's at the top of main.c.
1. The first is DEBUG and this is on for the UF2 I've included.  This adds a simple frame count and FPS on the top line of the screen.  This helped me know if I was making things better or worse.  When DEBUG is on you can also press the M key to toggle a map of the level showing the rays cast and the sprite locations.  This helped me refine my ray code and sprite, and I've just left it in for fun.
2. The second #define is TIMING, and this is off for the included UF2.  This adds 6 sub-timers to watch where core 0 is spending it's time.

## Comments

I wrote this for the RP2040, since that’s what I have.  The starting point was Blair Leduc's picocalc-text-starter code.

This is partly based on Gustavo Pezzi's excellent courses (https://pikuma.com) but his method uses lots of trig.  I also referenced Lode Vandevenne's website (https://lodev.org/cgtutor/raycasting.html) to understand using vectors to minimize the use of trig.

The program started by using the pico_float module but I was getting <20 fps.  I wrote the necessary math routines (mostly in assembly) to use 16.16 fixed point math that only requires the integer hardware capabilities, added trig lookup tables, split the workload between the 2 cores, skipped rendering transparent rows and columns of the sprites, increased the system clock, SPI and I2C speeds, etc, etc, etc. until it was fast enough to make me happy.

Core 0 does all the calculations and writing to the window_buffer.  Core 1 does all the sending of the window_buffer to the display.  The program treats the window_buffer as though it has 10 horizontal slices (can be varied in project.h).  Core 1 notes when it has sent a slice so that core 0 can start writing the next frame to that slice of the window_buffer.  This means most of the next frame writing is done while the current frame is sending.  This helps keep the frame rate high. Generally about 75-77 fps, but drops into the 50's if you stand close to the sprites.  The slowdown in because the slice must be drawn mutiple times (first the background walls followed by the visible sprites and when they're close they cover the whole slice).

## Warnings

I will not be maintaining or updating this repo.  Hopefully since it compiles and runs for me it will work for all Picocalc RP2040's.  I've included a UF2 for those who just want to see what it does.

I learned programming as a retirement hobby.  I didn’t like some of the “standard” C conventions, and so I did my own thing.  As long as my code was only for my own eyes this was a non-issue.  Since I’m posting this code you’ll have to live with my non-standard coding style.  ;-)

