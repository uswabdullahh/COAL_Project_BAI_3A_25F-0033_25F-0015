SUPER MARIO ENGINE - COAL SEMESTER PROJECT (EL2003, Fall 26)

Repository:  https://github.com/uswabdullahh/COAL_Project_BAI_3A_25F-0033_25F-0015

TEAM MEMBERS AND MODULES
Name                 Roll No.            Modules designed
Maila Mirza          [25F-0015]         6, 8, 10, 11, 12, 13, 14, 15
Uswa Abdullah        [25F-0033]         1, 2, 3, 4, 5, 7, 9

FILES
mario.asm                          Main file: ORG 100h, entry jump, includes modules 1-15
build.bat                          Build script (runs NASM)
modules\01_foundation.inc          Module 1: constants, variables, DOS exit
modules\02_video_graphics.inc      Module 2: video mode, PutPixel, FillRect, test screen
modules\03_level_map.inc           Module 3: level map, tiles, GetTile, ResetMap
modules\04_sprites.inc             Module 4: sprite data, DrawSprite
modules\05_frame_buffer.inc        Module 5: frame buffer, block fill and copy
modules\06_camera.inc              Module 6: camera and scrolling
modules\07_keyboard.inc            Module 7: keyboard interrupt handler
modules\08_timer.inc               Module 8: timer interrupt, game clock
modules\09_player_physics.inc      Module 9: player movement and physics
modules\10_collision.inc           Module 10: tile and entity collision
modules\11_enemies_shells.inc      Module 11: Goomba, Koopa, shells
modules\12_blocks_coins_powerups.inc  Module 12: blocks, coins, mushroom
modules\13_score_health_hud.inc    Module 13: score, health, lives, HUD
modules\14_game_states.inc         Module 14: state machine and screens
modules\15_restart_exit_main.inc   Module 15: restart, main loop, clean exit
MARIO.COM                          Compiled game (created by build.bat)

BUILD STEPS
1. Keep the modules folder next to mario.asm (the .inc files must stay in modules\).
2. Put nasm.exe in the project folder, or add NASM to the PATH.
3. Open a command prompt in the project folder and run:  build.bat
   This creates MARIO.COM.

RUN STEPS (DOSBox v0.74-3 or later)
1. Start DOSBox.
2. Run:
       mount d "D:\coal\project"
       d:
       mario.com
3. To debug, copy afd.exe into the project folder and run:  afd mario.com

CONTROLS
Up / Down        Move the title menu highlight
Enter            Select START / EXIT; continue on end screens
Left / Right     Walk (the sprite faces the last key pressed)
Left Shift       Run (hold)
Space            Jump (hold for a higher jump; only from solid ground)
P                Pause / resume
Esc              Back to title (from playing or paused); exit (from title)

MEMORY CHOICE
The frame buffer is 64,000 bytes in a separate memory segment, allocated with
INT 21h AH=48h at startup and freed on exit with AH=49h. Two level maps are kept:
an original (never changed) and a working copy (changed by blocks and coins).
ResetMap copies the original back with REP MOVSB.

GAME STATES
TITLE, PLAYING, PAUSED, DYING, LIFE LOST, WIN SEQUENCE, LEVEL COMPLETE,
GAME OVER, EXIT. The state variable indexes a jump table.
TITLE -> PLAYING on START. PLAYING -> PAUSED on P; -> DYING when Mario dies;
-> WIN SEQUENCE when he touches the flag; Esc -> TITLE.
PAUSED -> PLAYING on P; Esc -> TITLE.
DYING -> LIFE LOST (lives left) or GAME OVER (no lives).
LIFE LOST -> PLAYING after about 2 seconds (level restarts).
WIN SEQUENCE -> LEVEL COMPLETE; Enter -> TITLE.
GAME OVER -> TITLE on Enter.
EXIT restores the keyboard and timer vectors, returns to text mode, and exits to DOS.

DEBUG KEYS
C    Coins set to 99
K    Clock set to 5 seconds
S    Switch Small / Super (for testing)

DEVIATIONS FROM THE MANUAL
- Jump start speed is -6.5 px/frame (0F980h), not -5.5 (0FA80h) as in Appendix A.5.
  Note: -6.5 gives a jump of about 5.3 tiles, not 3.8 tiles
  as Section 5.2 requires. Either revert to 0FA80h or keep this entry with a reason.

BONUS FEATURES
none

