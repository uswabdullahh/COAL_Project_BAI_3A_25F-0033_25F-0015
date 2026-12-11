; name:    ResetLevelState
; purpose: put Mario, the camera, the clock and the level state back to the
;          start of a life (Small Mario, HP 1, clock 300, camera 0)
; inputs:  none
; outputs: Mario, camera, clock and enemy variables
; changes: none
ResetLevelState:
    mov word [mariox], MARIO_START_X
    mov byte [marioxfrac], 0
    mov word [marioy], MARIO_START_Y
    mov byte [marioyfrac], 0
    mov word [marioxspeed], 0
    mov word [marioyspeed], 0
    mov byte [facing], 0
    mov byte [onground], 0
    mov byte [form], 0          ; after a death Mario is always Small
    mov word [health], 1
    mov word [invulntimer], 0
    mov word [stompchain], 0
    mov byte [spaceprev], 0
    mov byte [dead], 0
    mov byte [deathpit], 0
    mov byte [mariohidden], 0
    mov byte [winphase], 0
    mov byte [flagtouch], 0
    mov word [flagrow], 0
    mov word [camerax], 0
    mov word [clock], START_TIME
    mov word [secticks], 0
    call ResetEnemies
    ret

; name:    ResetLevel
; purpose: start the level again: map, enemies, mushrooms, clock, camera and
;          Mario. Score, coins and lives are kept.
; inputs:  none
; outputs: all level variables
; changes: none
ResetLevel:
    call ResetMap
    call ResetLevelState
    ret

; name:    NewGame
; purpose: new game: score 0, coins 0, lives 3, and the level from the start
; inputs:  none
; outputs: score, coins, lives and the level
; changes: none
NewGame:
    mov word [score], 0
    mov word [score + 2], 0
    mov word [coins], 0
    mov word [lives], START_LIVES
    call ResetLevel
    ret

; name:    main
; purpose: program entry after the jump at the top of mario.asm: set up memory,
;          fonts, level and sprites, switch to mode 13h, install the keyboard and
;          timer handlers, then run the game loop until the state is EXIT
; inputs:  none
; outputs: none (exits to DOS with INT 21h AH=4Ch)
; changes: all (program exit)
main:
    call SetupMemory
    jnc memory_ok
    jmp nomemory
memory_ok:
    call InitFont
    call InitLevel
    call InitSprites
    call ResetMap
    call ResetLevelState

    push 13h
    call SetVideoMode

    call InstallHandlers
    sti
    mov ax, [tickcount]
    mov [lasttick], ax

gameloop:
    mov ax, [tickcount]        ; wait until the tick counter changes
    cmp ax, [lasttick]
    je gameloop
    mov bx, ax
    sub bx, [lasttick]         ; ticks since the last frame
    mov [lasttick], ax
    mov [frameticks], bx
    call UpdateKeyPrev         ; key snapshot of this frame (once, at the start)
    call RunState              ; the code of the current game state
    call CopyBufferToScreen
    cmp byte [gamestate], ST_EXIT
    je exitprogram
    jmp gameloop

exitprogram:
    cli
    call RestoreHandlers
    sti
    push 03h
    call SetVideoMode
    call FreeMemory
    mov ax, 4C00h
    int 21h

nomemory:
    mov dx, msgnomem
    mov ah, 09h
    int 21h
    mov ax, 4C01h
    int 21h
