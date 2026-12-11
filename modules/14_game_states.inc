; ---------------- main ----------------
; ---------------- module 14: game states ----------------

; name:    KeyHit
; purpose: was the key pressed in this frame? (down now, not down before)
; inputs:  stack: scan code
; outputs: AX = 1 or 0
; changes: AX
KeyHit:
    push bp
    mov bp, sp
    push bx
    mov bx, [bp+4]
    xor ax, ax
    cmp byte [keycur + bx], 0   ; snapshot of this frame, NOT the live table
    je kh_end
    cmp byte [keyprev + bx], 0
    jne kh_end
    mov ax, 1
kh_end:
    pop bx
    pop bp
    ret 2

; name:    UpdateKeyPrev
; purpose: take the key snapshot for this frame (call it ONCE, at the START of
;          the frame). keyprev = the snapshot of the last frame, keycur = the keys
;          held right now. KeyHit compares the two, so a key that goes down
;          while the frame is being drawn is still seen as new in the next frame.
; inputs:  none
; outputs: keyprev, keycur
; changes: none
UpdateKeyPrev:
    push ax
    push cx
    push si
    push di
    push es
    mov ax, ds
    mov es, ax
    cld
    mov si, keycur              ; old snapshot becomes the previous one
    mov di, keyprev
    mov cx, 128
    rep movsb
    cli                         ; copy the live table without a key slipping in
    mov si, keystate            ; live keys become the new snapshot
    mov di, keycur
    mov cx, 128
    rep movsb
    sti
    pop es
    pop di
    pop si
    pop cx
    pop ax
    ret

; name:    RunState
; purpose: jump table: call the code of the current game state (gamestate)
; inputs:  none (uses gamestate)
; outputs: none
; changes: none
RunState:
    push bx
    mov bl, [gamestate]
    xor bh, bh
    shl bx, 1                   ; table of words
    call word [statetable + bx]
    pop bx
    ret

; name:    DrawFrame
; purpose: draw a rectangle outline, 2 pixels thick
; inputs:  stack: x, y, width, height, colour
; outputs: none
; changes: none
DrawTitle:
    push ax
    push bx
    push C_SKY
    call ClearBuffer
    xor bx, bx
dt_hor:
    mov ax, bx
    shl ax, 4
    push T_BRICK
    push ax
    push 0
    call DrawTile               ; top row
    mov ax, bx
    shl ax, 4
    push T_BRICK
    push ax
    push 176
    call DrawTile               ; bottom row
    inc bx
    cmp bx, 20
    jb dt_hor
    mov bx, 1
dt_ver:
    mov ax, bx
    shl ax, 4
    push T_BRICK
    push 0
    push ax
    call DrawTile               ; left column
    mov ax, bx
    shl ax, 4
    push T_BRICK
    push 304
    push ax
    call DrawTile               ; right column
    inc bx
    cmp bx, 11
    jb dt_ver
    mov bx, 1
dt_gnd:
    mov ax, bx
    shl ax, 4
    push T_GROUND
    push ax
    push 160
    call DrawTile               ; ground
    inc bx
    cmp bx, 19
    jb dt_gnd

    push 24                     ; Mario and a Goomba on the ground
    push 144
    push spr_small_stand
    push 0
    call DrawSprite
    push 272
    push 144
    push spr_goomba
    push 0
    call DrawSprite

    push 122                    ; name with a shadow, drawn bold
    push 20
    push s_title
    push C_BLACK
    call DrawText
    push 120
    push 18
    push s_title
    push C_RED
    call DrawText
    push 121
    push 18
    push s_title
    push C_RED
    call DrawText
    push 116
    push 32
    push s_engine
    push C_WHITE
    call DrawText

    push 100                    ; menu box
    push 44
    push 120
    push 40
    push C_WHITE
    call FillRect
    push 102
    push 46
    push 116
    push 36
    push C_BLACK
    call FillRect
    mov ax, C_YELLOW            ; the selected item is yellow
    mov bx, C_WHITE
    cmp byte [menusel], 0
    je dt_colours
    xchg ax, bx
dt_colours:
    push 124
    push 52
    push s_start
    push ax
    call DrawText
    push 124
    push 68
    push s_exit
    push bx
    call DrawText
    mov ax, 52                  ; the arrow
    cmp byte [menusel], 0
    je dt_arrow
    mov ax, 68
dt_arrow:
    push 108
    push ax
    push '>'
    push C_YELLOW
    call DrawChar

    push 16                     ; controls panel: key : purpose
    push 89
    push 288
    push 50
    push C_BLACK
    call FillRect
    push 124
    push 91
    push s_ctl
    push C_YELLOW
    call DrawText
    push 22
    push 101
    push s_c1
    push C_WHITE
    call DrawText
    push 22
    push 110
    push s_c2
    push C_WHITE
    call DrawText
    push 22
    push 119
    push s_c3
    push C_WHITE
    call DrawText
    push 22
    push 128
    push s_c4
    push C_WHITE
    call DrawText
    push 172
    push 101
    push s_c5
    push C_WHITE
    call DrawText
    push 172
    push 110
    push s_c6
    push C_WHITE
    call DrawText
    push 172
    push 119
    push s_c7
    push C_WHITE
    call DrawText
    push 172
    push 128
    push s_c8
    push C_WHITE
    call DrawText

    push 49                     ; team names, black shadow
    push 143
    push s_team1
    push C_BLACK
    call DrawText
    push 48
    push 142
    push s_team1
    push C_WHITE
    call DrawText
    push 77
    push 152
    push s_team2
    push C_BLACK
    call DrawText
    push 76
    push 151
    push s_team2
    push C_WHITE
    call DrawText
    pop bx
    pop ax
    ret

; name:    StateTitle
; purpose: TITLE state. Up / Down move the highlight, Enter on START begins a
;          new game, Enter on EXIT or Esc leaves the program.
; inputs:  none
; outputs: gamestate, menusel
; changes: none
StateTitle:
    push ax
    push KEY_UP
    call KeyHit
    cmp ax, 0
    je stt_down
    mov byte [menusel], 0
stt_down:
    push KEY_DOWN
    call KeyHit
    cmp ax, 0
    je stt_enter
    mov byte [menusel], 1
stt_enter:
    push KEY_ENTER
    call KeyHit
    cmp ax, 0
    je stt_esc
    cmp byte [menusel], 0
    jne stt_leave
    call NewGame
    mov byte [gamestate], ST_PLAYING
    jmp stt_end
stt_leave:
    mov byte [gamestate], ST_EXIT
    jmp stt_end
stt_esc:
    push KEY_ESC
    call KeyHit
    cmp ax, 0
    je stt_draw
    mov byte [gamestate], ST_EXIT
    jmp stt_end
stt_draw:
    call DrawTitle
stt_end:
    pop ax
    ret

; name:    CheckEndings
; purpose: frame step 7: Mario dead (enemy, pit) or the clock at 0, or the
;          flag pole touched. Starts the matching state.
; inputs:  none
; outputs: gamestate
; changes: none
CheckEndings:
    cmp word [clock], 0
    jne ce_dead
    mov byte [dead], 1          ; the clock at 0 kills Mario
ce_dead:
    cmp byte [dead], 0
    je ce_flag
    call StartDying
    ret
ce_flag:
    cmp byte [flagtouch], 0
    je ce_end
    call StartWin
ce_end:
    ret

; name:    StatePlaying
; purpose: PLAYING state, the frame order of Section 5.13
; inputs:  none
; outputs: all game variables
; changes: none
StatePlaying:
    push ax
    push KEY_ESC
    call KeyHit
    cmp ax, 0
    je sp_p
    mov byte [gamestate], ST_TITLE
    jmp sp_end
sp_p:
    push KEY_P
    call KeyHit
    cmp ax, 0
    je sp_run
    mov byte [gamestate], ST_PAUSED
    jmp sp_draw                 ; the picture stays visible
sp_run:
    call DebugKeys
    call UpdateMario            ; 3: Mario (keys are read from keystate)
    call UpdateEnemies          ; 4: enemies, shells, mushrooms
    call EnemiesVsMario         ; 5: stomp, damage, kick, collect
    call CollectCoins
    push word [frameticks]      ; 6: clock and invulnerability
    call UpdateClock
    call UpdateInvuln
    call CheckEndings           ; 7: death, flag pole
    cmp byte [gamestate], ST_PLAYING
    jne sp_draw
    call UpdateCamera           ; 8: camera
sp_draw:
    call DrawScene              ; 9: draw everything
sp_end:
    pop ax
    ret

; name:    DrawPauseBox
; purpose: the PAUSED message on top of the frozen picture
; inputs:  none
; outputs: none
; changes: none
DrawPauseBox:
    push 64
    push 72
    push 192
    push 48
    push C_BLACK
    call FillRect
    push 64
    push 72
    push 192
    push 48
    push C_WHITE
    call DrawFrame
    push 124
    push 82
    push s_paused
    push C_YELLOW
    call DrawText
    push 76
    push 100
    push s_pausehelp
    push C_WHITE
    call DrawText
    ret

; name:    StatePaused
; purpose: PAUSED state. Nothing updates. P resumes, Esc goes to the title.
; inputs:  none
; outputs: gamestate
; changes: none
StatePaused:
    push ax
    push KEY_P
    call KeyHit
    cmp ax, 0
    je spa_esc
    mov byte [gamestate], ST_PLAYING
    jmp spa_end
spa_esc:
    push KEY_ESC
    call KeyHit
    cmp ax, 0
    je spa_draw
    mov byte [gamestate], ST_TITLE
    jmp spa_end
spa_draw:
    call DrawScene
    call DrawPauseBox
spa_end:
    pop ax
    ret

; name:    StartDying
; purpose: Mario died: freeze everything, jumping pose, a hop of about 48
;          pixels (no hop after a pit)
; inputs:  none
; outputs: gamestate, statetimer, Mario
; changes: none
StartDying:
    mov byte [gamestate], ST_DYING
    mov word [statetimer], DYING_TIME
    mov word [marioxspeed], 0
    mov byte [onground], 0
    mov word [marioyspeed], 0
    cmp byte [deathpit], 0
    jne sdy_nohop
    mov word [marioyspeed], DEATH_HOP
sdy_nohop:
    ret

; name:    StateDying
; purpose: DYING state (Section 5.8): Mario goes up and falls off the screen
;          with gravity and no collisions. Enemies, clock and keys are frozen.
;          After the animation: lives - 1, then LIFE LOST or GAME OVER.
; inputs:  none
; outputs: gamestate, lives
; changes: none
StateDying:
    push ax
    mov ax, [marioyspeed]
    add ax, GRAVITY
    cmp ax, MAX_FALL
    jle sdy_store
    mov ax, MAX_FALL
sdy_store:
    mov [marioyspeed], ax
    add [marioyfrac], al
    mov al, ah
    cbw
    adc ax, 0
    add [marioy], ax
    call DrawScene
    dec word [statetimer]
    jnz sdy_end
    dec word [lives]
    mov word [statetimer], LIFELOST_TIME
    cmp word [lives], 0
    je sdy_over
    mov byte [gamestate], ST_LIFELOST
    jmp sdy_end
sdy_over:
    mov byte [gamestate], ST_GAMEOVER
sdy_end:
    pop ax
    ret

; name:    StateLifeLost
; purpose: LIFE LOST state: world name, Mario icon and lives left for about
;          2 seconds, then the level starts again (score and coins are kept)
; inputs:  none
; outputs: gamestate
; changes: none
StateLifeLost:
    push ax
    push C_BLACK
    call ClearBuffer
    call DrawHUD
    push 124
    push 72
    push s_world
    push C_WHITE
    call DrawText
    push 116
    push 96
    push spr_small_stand
    push 0
    call DrawSprite
    push 140
    push 100
    push 'x'
    push C_WHITE
    call DrawChar
    mov ax, 1
    cmp word [lives], 10
    jb sll_num
    mov ax, 2
sll_num:
    push 152
    push 100
    push word [lives]
    push ax
    push C_WHITE
    call DrawNumber
    dec word [statetimer]
    jnz sll_end
    call ResetLevel
    mov byte [gamestate], ST_PLAYING
sll_end:
    pop ax
    ret

; name:    StartWin
; purpose: Mario touched the flag pole: flag points by height, he snaps to
;          the pole. The clock stops because it only runs while PLAYING.
; inputs:  none
; outputs: gamestate, score, Mario
; changes: none
StartWin:
    push bx
    mov byte [gamestate], ST_WIN
    mov byte [winphase], 0
    mov bx, [flagrow]
    cmp bx, 11
    jbe sw_points
    mov bx, 11
sw_points:
    shl bx, 1
    push word [flagpts + bx]
    call AddScore
    mov word [mariox], POLE_COL * TILE_SIZE
    mov byte [marioxfrac], 0
    mov word [marioxspeed], 0
    mov word [marioyspeed], 0
    mov byte [onground], 1
    mov byte [facing], 0
    pop bx
    ret

; name:    StartComplete
; purpose: end of the win sequence: time left x 50 is added to the score
; inputs:  none
; outputs: gamestate, score, timebonus
; changes: none
StartComplete:
    push ax
    push bx
    push dx
    mov ax, [clock]
    mov bx, 50
    mul bx                      ; at most 300 * 50, fits in AX
    mov [timebonus], ax
    push ax
    call AddScore
    mov byte [gamestate], ST_COMPLETE
    pop dx
    pop bx
    pop ax
    ret

; name:    StateWin
; purpose: WIN SEQUENCE state (Section 5.11): Mario slides down the pole
;          (about 1 s), walks to the castle (about 1 s) and disappears.
;          Clock and keys are frozen.
; inputs:  none
; outputs: gamestate
; changes: none
StateWin:
    cmp byte [winphase], 0
    jne stw_walk
    add word [marioy], 3        ; slide down
    cmp word [marioy], BASE_FEET_Y
    jl stw_draw
    mov word [marioy], BASE_FEET_Y
    mov byte [winphase], 1
    mov word [statetimer], WIN_WALK
    mov word [marioxspeed], 1   ; any speed above 0 shows the run picture
    jmp stw_draw
stw_walk:
    add word [mariox], 2
    dec word [statetimer]
    jnz stw_draw
    mov byte [mariohidden], 1   ; he is inside the castle
    call StartComplete
stw_draw:
    call DrawScene
    ret

; name:    StateComplete
; purpose: LEVEL COMPLETE state: score, coins, time left and the bonus.
;          Enter goes back to the title.
; inputs:  none
; outputs: gamestate
; changes: none
StateComplete:
    push ax
    push KEY_ENTER
    call KeyHit
    cmp ax, 0
    je stc_draw
    mov byte [gamestate], ST_TITLE
    jmp stc_end
stc_draw:
    push C_BLACK
    call ClearBuffer
    push 8
    push 8
    push 304
    push 184
    push C_YELLOW
    call DrawFrame
    push 104
    push 32
    push s_complete
    push C_YELLOW
    call DrawText
    push 72
    push 72
    push s_score
    push C_WHITE
    call DrawText
    push 160
    push 72
    call DrawScore
    push 72
    push 88
    push s_coins
    push C_WHITE
    call DrawText
    push 160
    push 88
    push word [coins]
    push 2
    push C_WHITE
    call DrawNumber
    push 72
    push 104
    push s_timeleft
    push C_WHITE
    call DrawText
    push 160
    push 104
    push word [clock]
    push 3
    push C_WHITE
    call DrawNumber
    push 192
    push 104
    push s_times50
    push C_WHITE
    call DrawText
    push 72
    push 120
    push s_bonus
    push C_WHITE
    call DrawText
    push 160
    push 120
    push word [timebonus]
    push 5
    push C_LGREEN
    call DrawNumber
    push 116
    push 160
    push s_enter
    push C_LGREEN
    call DrawText
stc_end:
    pop ax
    ret

; name:    StateGameOver
; purpose: GAME OVER state: final score. Enter goes back to the title.
; inputs:  none
; outputs: gamestate
; changes: none
StateGameOver:
    push ax
    push KEY_ENTER
    call KeyHit
    cmp ax, 0
    je sgo_draw
    mov byte [gamestate], ST_TITLE
    jmp sgo_end
sgo_draw:
    push C_BLACK
    call ClearBuffer
    push 8
    push 8
    push 304
    push 184
    push C_RED
    call DrawFrame
    push 124
    push 72
    push s_gameover
    push C_RED
    call DrawText
    push 84
    push 100
    push s_final
    push C_WHITE
    call DrawText
    push 188
    push 100
    call DrawScore
    push 116
    push 150
    push s_enter
    push C_LGREEN
    call DrawText
sgo_end:
    pop ax
    ret

; name:    StateExit
; purpose: EXIT state: the main loop leaves the game (clean exit)
; inputs:  none
; outputs: none
; changes: none
StateExit:
    ret

