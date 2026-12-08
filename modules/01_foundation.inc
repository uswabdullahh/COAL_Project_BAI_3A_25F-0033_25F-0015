; ---------------- constants (module 1) ----------------
SCREEN_W    equ 320
SCREEN_H    equ 200
TILE_SIZE   equ 16
MAP_W       equ 60
MAP_H       equ 12
MAP_SIZE    equ MAP_W * MAP_H
MAP_PX_W    equ MAP_W * TILE_SIZE       ; 960
MAP_PX_H    equ MAP_H * TILE_SIZE       ; 192
MAX_CAMERA  equ MAP_PX_W - SCREEN_W     ; 640
TILE_COUNT  equ 16

; colours (default VGA palette)
C_BLACK     equ 0
C_GREEN     equ 2
C_RED       equ 4
C_BROWN     equ 6
C_GRAY      equ 7
C_SKY       equ 9
C_LGREEN    equ 10
C_LRED      equ 12
C_YELLOW    equ 14
C_WHITE     equ 15

; scan codes
KEY_ESC     equ 01h
KEY_ENTER   equ 1Ch
KEY_P       equ 19h
KEY_SPACE   equ 39h
KEY_LSHIFT  equ 2Ah
KEY_UP      equ 48h
KEY_DOWN    equ 50h
KEY_LEFT    equ 4Bh
KEY_RIGHT   equ 4Dh
KEY_T       equ 14h
KEY_S       equ 1Fh                 ; test key: Small / Super
KEY_C       equ 2Eh                 ; debug key: coins = 99
KEY_K       equ 25h                 ; debug key: clock = 5 seconds

; game limits
START_LIVES equ 3
MAX_LIVES   equ 99
START_TIME  equ 300
MAX_ENEMIES equ 8
COIN_LIFE   equ 100
TICKS_PER_SEC equ 30
CHAIN_STEP    equ 6069          ; old handler needs 18.2 calls a second:
CHAIN_LIMIT   equ 10000         ; 30 ticks * 6069 / 10000 = 18.2
CAM_MIDDLE    equ 160
MARIO_START_X equ 32
MARIO_START_Y equ 160               ; y of Mario's FEET (row 10 starts at y = 160)
MODE_SOLID    equ 0                 ; TestPoint: is the tile solid
MODE_FLAG     equ 1                 ; TestPoint: is the tile the flag pole

; enemies (module 11): 8 records of 16 bytes
ENEMY_SIZE    equ 16
ENEMY_SLOTS   equ 8
E_TYPE        equ 0                 ; 0 = free, 1 = Goomba, 2 = Koopa
E_STATE       equ 1                 ; 0 wait, 1 walk, 2 flat, 3 shell, 4 sliding shell
E_X           equ 2                 ; world x (word)
E_Y           equ 4                 ; y of the top (word)
E_XFRAC       equ 6
E_YFRAC       equ 7
E_SPEED       equ 8                 ; 8.8, always positive
E_DIR         equ 10                ; 0 = right, 1 = left
E_TIMER       equ 12                ; flat time or kick grace (word)
E_YSPEED      equ 14                ; 8.8
ET_GOOMBA     equ 1
ET_KOOPA      equ 2
ET_MUSHROOM   equ 3                 ; the mushroom uses an enemy record too
MUSHROOM_SPEED equ 0100h            ; 1.0 px/frame
ES_WAIT       equ 0
ES_WALK       equ 1
ES_FLAT       equ 2
ES_SHELL      equ 3
ES_SLIDE      equ 4
GOOMBA_SPEED  equ 0080h             ; 0.5
KOOPA_SPEED   equ 00C0h             ; 0.75
SHELL_SPEED   equ 0300h             ; 3.0
FLAT_TIME     equ 30                ; about 1 second
KICK_GRACE    equ 8                 ; frames a kicked shell ignores Mario
INVULN_TIME   equ 60                ; about 2 seconds

; game states (module 14)
ST_TITLE      equ 0
ST_PLAYING    equ 1
ST_PAUSED     equ 2
ST_DYING      equ 3
ST_LIFELOST   equ 4
ST_WIN        equ 5
ST_COMPLETE   equ 6
ST_GAMEOVER   equ 7
ST_EXIT       equ 8
DYING_TIME    equ 45                ; about 1.5 seconds
LIFELOST_TIME equ 60                ; about 2 seconds
WIN_WALK      equ 24                ; frames Mario walks to the castle
POLE_COL      equ 56                ; map column of the flag pole
BASE_FEET_Y   equ 144               ; feet y when he stands on the base block
DEATH_HOP     equ 0FB20h            ; -4.875 px/frame: rises about 48 pixels

; physics constants, 8.8 fixed point, about 30 frames a second (Appendix A.5)
WALK_ACCEL    equ 0020h             ; 0.125 px/frame
FRICTION      equ 0010h             ; 0.0625
MAX_WALK      equ 0180h             ; 1.5
MAX_RUN       equ 0280h             ; 2.5
GRAVITY       equ 0040h             ; 0.25
JUMP_START    equ 0F980h            ; -6.5 (was 0FA80h = -5.5, too low to land on the blocks)
JUMP_CUTOFF   equ 0FE00h            ; -2.0
MAX_FALL      equ 0400h             ; 4.0
STOMP_BOUNCE  equ 0FD00h            ; -3.0 (used in module 10)
MARIO_MAX_X   equ MAP_PX_W - TILE_SIZE

; tile codes
T_SKY       equ 0
T_GROUND    equ 1
T_BRICK     equ 2
T_QCOIN     equ 3
T_QMUSH     equ 4
T_EMPTY     equ 5
T_PIPE_TL   equ 6
T_PIPE_TR   equ 7
T_PIPE_BL   equ 8
T_PIPE_BR   equ 9
T_STAIR     equ 10
T_COIN      equ 11
T_POLE      equ 12
T_FLAGBASE  equ 13
T_POLETOP   equ 14
T_CASTLE    equ 15

; ---------------- variables ----------------
; interrupts and memory
oldint8off:   dw 0
oldint8seg:   dw 0
oldint9off:   dw 0
oldint9seg:   dw 0
frameseg:     dw 0
tickcount:    dw 0
lasttick:     dw 0
secticks:     dw 0
chainacc:     dw 0                      ; decides when to call the old handler
handlerson:   db 0

; keys
keystate:     times 128 db 0

; camera
camerax:      dw 0

; hero data
; position = whole pixels in a word + fraction in a byte (the level is wider
; than 256 pixels, so one 8.8 word is too small). Speed is a real 8.8 word.
; marioy is the y of the FEET, so the sprite top = marioy - height
mariox:       dw MARIO_START_X          ; whole pixels, world x
marioxfrac:   db 0                      ; fraction of a pixel
marioy:       dw MARIO_START_Y
marioyfrac:   db 0
marioxspeed:  dw 0                      ; 8.8, negative = left
marioyspeed:  dw 0                      ; 8.8, negative = up
facing:       db 0                      ; 0 = right, 1 = left
onground:     db 0                      ; 1 = standing on solid ground
form:         db 0                      ; 0 = Small, 1 = Super
health:       dw 1                      ; hp, 1 or 2
invulntimer:  dw 0                      ; ticks of invulnerability left
stompchain:   dw 0                      ; stomps since last on the ground
spaceprev:    db 0                      ; Space state in the last frame
prevfeety:    dw 0                      ; feet y in the last frame (stomp test)
dead:         db 0                      ; 1 = Mario fell into a pit
flagtouch:    db 0                      ; 1 = Mario touched the flag pole
flagrow:      dw 0                      ; map row of his feet at that moment

; enemies. record: type, state, x, y, x fraction, y fraction, speed,
; direction, spare, timer, y speed
enemies:      times ENEMY_SIZE * ENEMY_SLOTS db 0
eoldx:        dw 0                      ; position before an enemy moved
eoldfrac:     db 0
stomppoints:  dw 100, 200, 400, 500, 800, 1000, 2000, 4000, 5000, 8000

; start positions: 4 Goombas, 2 Koopas (two free slots at the end)
enemyinit:
    db ET_GOOMBA, ES_WAIT
    dw 256, 144
    db 0, 0
    dw GOOMBA_SPEED
    db 1, 0
    dw 0, 0
    db ET_GOOMBA, ES_WAIT
    dw 288, 144
    db 0, 0
    dw GOOMBA_SPEED
    db 1, 0
    dw 0, 0
    db ET_KOOPA, ES_WAIT
    dw 480, 144
    db 0, 0
    dw KOOPA_SPEED
    db 1, 0
    dw 0, 0
    db ET_GOOMBA, ES_WAIT
    dw 608, 144
    db 0, 0
    dw GOOMBA_SPEED
    db 1, 0
    dw 0, 0
    db ET_GOOMBA, ES_WAIT
    dw 704, 144
    db 0, 0
    dw GOOMBA_SPEED
    db 1, 0
    dw 0, 0
    db ET_KOOPA, ES_WAIT
    dw 784, 144
    db 0, 0
    dw KOOPA_SPEED
    db 1, 0
    dw 0, 0
    times 32 db 0

; sprite for every pose: stand, run, jump (Small first, then Super)
posetable:    dw spr_small_stand, spr_small_run, spr_small_jump
              dw spr_super_stand, spr_super_run, spr_super_jump

; score, coins, lives, clock (used in later modules)
score:        dw 0, 0                   ; 32 bit: low word, high word
coins:        dw 0
lives:        dw START_LIVES
clock:        dw START_TIME

; enemies will be added in later modules

; text and test variables
fontseg:      dw 0
fontoff:      dw 0
scorebuf:     db '000000', 0
numbuf:       times 8 db 0
ten:          dw 10

; game state machine
gamestate:    db ST_TITLE
menusel:      db 0                      ; 0 = START GAME, 1 = EXIT
statetimer:   dw 0
frameticks:   dw 0                      ; timer ticks since the last frame
winphase:     db 0                      ; 0 = slide down the pole, 1 = walk
mariohidden:  db 0
deathpit:     db 0                      ; 1 = Mario died in a pit
timebonus:    dw 0                      ; time left x 50
keyprev:      times 128 db 0            ; key snapshot of the previous frame
keycur:       times 128 db 0            ; key snapshot of this frame (taken once, at the start)

; one address per state, the state number is the index
statetable:   dw StateTitle, StatePlaying, StatePaused, StateDying
              dw StateLifeLost, StateWin, StateComplete, StateGameOver
              dw StateExit

; points for touching the flag pole, index = map row of Mario's feet
flagpts:      dw 5000, 5000, 5000, 5000, 2000, 800, 400, 400, 100, 100, 100, 100

s_title:      db 'SUPER MARIO', 0
s_engine:     db 'E N G I N E', 0
s_start:      db 'START GAME', 0
s_exit:       db 'EXIT', 0
s_team1:      db 'Group: 25F-0779(Sana Sheikh)', 0
s_team2:      db '25F-0530(Nadia Farid)', 0
s_ctl:        db 'CONTROLS', 0
s_c1:         db 'Left/Right: Move', 0
s_c2:         db 'Shift: Run', 0
s_c3:         db 'Space: Jump', 0
s_c4:         db 'Hold Space: Higher', 0
s_c5:         db 'Up/Down: Menu', 0
s_c6:         db 'Enter: Select', 0
s_c7:         db 'P: Pause/Resume', 0
s_c8:         db 'Esc: Back/Exit', 0
s_paused:     db 'PAUSED', 0
s_pausehelp:  db 'P RESUME   ESC TITLE', 0
s_world:      db 'WORLD 1-1', 0
s_gameover:   db 'GAME OVER', 0
s_final:      db 'FINAL SCORE', 0
s_enter:      db 'PRESS ENTER', 0
s_complete:   db 'LEVEL COMPLETE', 0
s_score:      db 'SCORE', 0
s_coins:      db 'COINS', 0
s_timeleft:   db 'TIME LEFT', 0
s_times50:    db 'X 50', 0
s_bonus:      db 'BONUS', 0
testmode:     db 0
lastt:        db 0
lasts:        db 0

msgnomem:     db 'Not enough memory', 13, 10, '$'

lblscore:     db 'SCORE', 0
lblcoins:     db 'COINS', 0
lblworld:     db 'WORLD', 0
lbltime:      db 'TIME', 0
lbllives:     db 'LIVES', 0
lblhealth:    db 'HEALTH', 0
txtworld:     db '1-1', 0
txtmx:        db 'MX', 0
txtcx:        db 'CX', 0
txtsx:        db 'SX', 0

; keys shown by DrawKeyTest: right, shift, space
testkeys:     db KEY_RIGHT, KEY_LSHIFT, KEY_SPACE

; sprite test screen (press T): x, y, sprite, flags
; flags: 1 = mirror, 2 = 32 rows high, 4 = blink
spritetests:
    dw 8,24,spr_small_stand,0
    dw 32,24,spr_small_run,0
    dw 56,24,spr_small_jump,0
    dw 80,24,spr_mushroom,0
    dw 104,24,spr_coin,0
    dw 128,24,spr_goomba,0
    dw 152,24,spr_goomba_flat,0
    dw 176,24,spr_koopa,0
    dw 200,24,spr_shell,0
    dw 8,48,spr_small_stand,1
    dw 32,48,spr_small_run,1
    dw 56,48,spr_small_jump,1
    dw 80,48,spr_mushroom,1
    dw 104,48,spr_coin,1
    dw 128,48,spr_goomba,1
    dw 152,48,spr_goomba_flat,1
    dw 176,48,spr_koopa,1
    dw 200,48,spr_shell,1
    dw 8,80,spr_super_stand,2
    dw 32,80,spr_super_run,2
    dw 56,80,spr_super_jump,2
    dw 96,80,spr_super_stand,3
    dw 120,80,spr_super_run,3
    dw 144,80,spr_super_jump,3
    dw -8,130,spr_small_stand,0
    dw 312,130,spr_small_stand,0
    dw -8,150,spr_small_stand,1
    dw 312,150,spr_small_stand,1
    dw 232,-8,spr_small_run,0
    dw 232,192,spr_small_run,0
    dw 260,-16,spr_super_stand,2
    dw 200,180,spr_super_stand,2
    dw 270,100,spr_small_stand,4
    dw 7FFFh

; colours shown on the test bar
testcolors:   db C_SKY, C_GREEN, C_LGREEN, C_BROWN, C_RED, C_LRED, C_YELLOW, C_WHITE, C_GRAY

