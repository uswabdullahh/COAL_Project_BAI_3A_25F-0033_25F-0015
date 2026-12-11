; name:    UpdateMario
; purpose: module 9, Mario's movement and physics (Section 5.2).
;          Walk / run with acceleration and friction, jump on the ground
;          only, variable jump height, gravity, maximum fall speed.
;          Positions use whole pixels + fraction, speeds are 8.8.
; inputs:  none (uses keystate and the hero data)
; outputs: hero data
; changes: none
; module 10 parts: CollideX, CollideY and CheckPitFlag
UpdateMario:
    push ax
    push bx
    push dx
    mov ax, [marioy]
    mov [prevfeety], ax         ; for the stomp test

    ; ---- horizontal speed ----
    mov ax, MAX_WALK            ; ax = speed limit
    cmp byte [keystate + KEY_LSHIFT], 0
    je um_limit
    mov ax, MAX_RUN
um_limit:
    mov bx, [marioxspeed]
    cmp byte [keystate + KEY_RIGHT], 0
    je um_noright
    cmp byte [keystate + KEY_LEFT], 0
    jne um_friction             ; both keys held: same as no key
    mov byte [facing], 0
    add bx, WALK_ACCEL
    cmp bx, ax
    jg _sk6
    jmp um_hdone
_sk6:
    mov bx, ax                  ; not faster than the limit
    jmp um_hdone
um_noright:
    cmp byte [keystate + KEY_LEFT], 0
    je um_friction
    mov byte [facing], 1
    sub bx, WALK_ACCEL
    mov dx, ax
    neg dx                      ; dx = -limit
    cmp bx, dx
    jge um_hdone
    mov bx, dx
    jmp um_hdone
um_friction:
    cmp bx, 0
    jle um_fneg
    sub bx, FRICTION            ; moving right: slow down
    jge um_hdone
    xor bx, bx
    jmp um_hdone
um_fneg:
    je um_hdone                 ; already 0
    add bx, FRICTION            ; moving left: slow down
    jle um_hdone
    xor bx, bx
um_hdone:
    mov [marioxspeed], bx

    ; ---- move in x: fraction byte first, the carry goes to the whole part
    mov al, [marioxspeed]
    add [marioxfrac], al
    mov al, [marioxspeed + 1]   ; whole pixels of the speed (signed)
    cbw
    adc ax, 0
    add [mariox], ax

    cmp word [mariox], 0        ; the level has two ends
    jge um_xmax
    mov word [mariox], 0
    mov word [marioxspeed], 0
um_xmax:
    cmp word [mariox], MARIO_MAX_X
    jle um_collx
    mov word [mariox], MARIO_MAX_X
    mov word [marioxspeed], 0
um_collx:
    call CollideX               ; walls (one axis at a time, x first)

    ; ---- jump: Space must be pressed again, and Mario must be on the ground
um_jump:
    cmp byte [keystate + KEY_SPACE], 0
    je um_nojump
    cmp byte [spaceprev], 0
    jne um_nojump               ; Space was already down
    cmp byte [onground], 0
    je um_nojump                ; no jump in the air
    mov word [marioyspeed], JUMP_START
    mov byte [onground], 0
um_nojump:
    mov al, [keystate + KEY_SPACE]
    mov [spaceprev], al

    ; ---- variable jump height: Space released while rising fast
    cmp word [marioyspeed], 0
    jge um_gravity              ; not rising
    cmp byte [keystate + KEY_SPACE], 0
    jne um_gravity              ; Space still held
    cmp word [marioyspeed], JUMP_CUTOFF
    jge um_gravity              ; already slower than the cut-off
    mov word [marioyspeed], JUMP_CUTOFF

    ; ---- gravity
um_gravity:
    mov bx, [marioyspeed]
    add bx, GRAVITY
    cmp bx, MAX_FALL
    jle um_ystore
    mov bx, MAX_FALL
um_ystore:
    mov [marioyspeed], bx

    ; ---- move in y
    mov al, [marioyspeed]
    add [marioyfrac], al
    mov al, [marioyspeed + 1]
    cbw
    adc ax, 0
    add [marioy], ax

    ; ---- floors, ceilings, pit, flag pole
    call CollideY
    call CheckPitFlag
    pop dx
    pop bx
    pop ax
    ret

; name:    MarioHeight
; purpose: height of Mario's hitbox in pixels (16 Small, 32 Super)
; inputs:  none
; outputs: AX = 16 or 32
; changes: AX
MarioHeight:
    mov ax, 16
    cmp byte [form], 0
    je mh_end
    mov ax, 32
mh_end:
    ret

; name:    TestPoint
; purpose: look at the tile at a pixel of the level (uses GetTile)
; inputs:  stack: pixel x, pixel y, mode (MODE_SOLID or MODE_FLAG)
; outputs: AX = 1 if the tile is solid (mode 0) or is the flag pole (mode 1)
;          solid tiles: ground, brick, ? blocks, empty block, pipes, stairs
;          and the flag base block
; changes: AX
