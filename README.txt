SUPER MARIO ENGINE - MODULAR NASM SOURCE

Build (from this folder):
    nasm mario.asm -f bin -o MARIO.COM

Run MARIO.COM inside DOSBox.

The main file contains ORG 100h and the entry jump. It includes the 15 module files
in the order listed in the semester-project PDF. Shared constants and data are kept
in Module 1; map/tile assets and sprite assets are placed with Modules 3 and 4.
The original procedures and logic are preserved from the supplied Pasted text.txt.

Module map:
01 Foundation and shared constants/data
02 Video mode, pixel/rectangle drawing and frame outline
03 Level map, tiles, map reset and map drawing
04 Sprite data, sprite initialization and sprite drawing
05 Frame buffer and memory allocation/copy
06 Camera and scrolling
07 Keyboard interrupt handler
08 Timer interrupt, handler installation/restoration and game clock
09 Player movement and physics
10 Tile/entity collision and stomp/hurt checks
11 Enemies, Goombas, Koopas and shells
12 Blocks, coins and mushroom power-ups
13 Score, health, lives, text, numbers and HUD
14 Game states, screens and menus
15 Level reset, new game, main loop and clean exit

Note: NASM include files must remain in the modules subfolder.
