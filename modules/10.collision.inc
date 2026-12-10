TestPoint:
    push bp
    mov bp, sp
    push word [bp+8]            ; pixel x
    push word [bp+6]            ; pixel y
    call GetTile                ; AX = tile code
    cmp word [bp+4], 0
    jne tp_flag
    cmp ax, T_GROUND
    jb tp_no                    ; sky
    cmp ax, T_STAIR
    jbe tp_yes                  ; codes 1 to 10
    cmp ax, T_FLAGBASE
    je tp_yes
    jmp tp_no
tp_flag:
    cmp ax, T_POLE
    je tp_yes
    cmp ax, T_POLETOP
    je tp_yes
tp_no:
    xor ax, ax
    jmp tp_end
tp_yes:
    mov ax, 1
tp_end:
    pop bp
    ret 6

; name:    ScanColumn
; purpose: test Mario's body along one pixel column. The points are the
;          bottom row, then every 16 rows up, and the top row, so no tile
;          row of his body is skipped.
; inputs:  stack: pixel x, mode (MODE_SOLID or MODE_FLAG)
; outputs: AX = 1 if any point matches, 0 if none
; changes: AX
ScanColumn:
    push bp
    mov bp, sp
    push bx
    push dx
    call MarioHeight
    mov dx, [marioy]
    sub dx, ax                  ; dx = top row of Mario
    mov bx, [marioy]
    dec bx                      ; bx = bottom row of Mario
scol_loop:
    cmp bx, dx
    jl scol_top
    push word [bp+6]
    push bx
    push word [bp+4]
    call TestPoint
    cmp ax, 0
    jne scol_end
    sub bx, 16
    jmp scol_loop
scol_top:
    push word [bp+6]
    push dx
    push word [bp+4]
    call TestPoint
scol_end:
    pop dx
    pop bx
    pop bp
    ret 4

; name:    CollideX
; purpose: after Mario moved sideways: if the side he moves towards is inside
;          a solid tile, put him against the wall and set his x speed to 0.
;          The hitbox is 12 pixels wide (x + 2 to x + 13).
; inputs:  none
; outputs: mariox, marioxfrac, marioxspeed
; changes: none
CollideX:
    push ax
    push bx
    cmp word [marioxspeed], 0
    jne _sk7
    jmp cdx_end
_sk7:
    jl cdx_left
    mov bx, [mariox]
    add bx, 13                  ; right edge of the hitbox
    push bx
    push MODE_SOLID
    call ScanColumn
    cmp ax, 0
    je cdx_end
    shr bx, 4
    shl bx, 4                   ; left side of the wall tile
    sub bx, 14                  ; right edge of Mario touches the wall
    mov [mariox], bx
    jmp cdx_stop
cdx_left:
    mov bx, [mariox]
    add bx, 2                   ; left edge of the hitbox
    push bx
    push MODE_SOLID
    call ScanColumn
    cmp ax, 0
    je cdx_end
    shr bx, 4
    inc bx
    shl bx, 4                   ; right side of the wall tile
    sub bx, 2
    mov [mariox], bx
cdx_stop:
    mov byte [marioxfrac], 0
    mov word [marioxspeed], 0
cdx_end:
    pop bx
    pop ax
    ret

; name:    CollideY
; purpose: after Mario moved up or down.
;          Falling or standing: put him on top of the tile, onground = 1,
;          speed 0, stomp chain 0.
;          Rising: if his head is inside a solid tile, put him under it,
;          speed 0 and call HitBlock for the tile above the middle of
;          his head.
; inputs:  none
; outputs: marioy, marioyfrac, marioyspeed, onground, stompchain
; changes: none
CollideY:
    push ax
    push bx
    push cx
    push dx
    cmp word [marioyspeed], 0
    jge cdy_down
    jmp cdy_up
cdy_down:
    mov bx, [marioy]
    dec bx                      ; bottom pixel row of Mario
    mov cx, [mariox]
    add cx, 2                   ; left foot
    push cx
    push bx
    push MODE_SOLID
    call TestPoint
    cmp ax, 0
    jne cdy_snap
    mov cx, [mariox]
    add cx, 13                  ; right foot
    push cx
    push bx
    push MODE_SOLID
    call TestPoint
    cmp ax, 0
    je cdy_probe
cdy_snap:
    shr bx, 4
    shl bx, 4                   ; top of the tile he sank into
    mov [marioy], bx
    mov byte [marioyfrac], 0
cdy_probe:
    mov bx, [marioy]            ; is there ground right under the feet?
    mov cx, [mariox]
    add cx, 2
    push cx
    push bx
    push MODE_SOLID
    call TestPoint
    cmp ax, 0
    jne cdy_ground
    mov cx, [mariox]
    add cx, 13
    push cx
    push bx
    push MODE_SOLID
    call TestPoint
    cmp ax, 0
    jne cdy_ground
    mov byte [onground], 0
    jmp cdy_end
cdy_ground:
    mov byte [onground], 1
    mov word [marioyspeed], 0
    mov byte [marioyfrac], 0
    mov word [stompchain], 0    ; landing resets the stomp chain
    jmp cdy_end
cdy_up:
    mov byte [onground], 0
    call MarioHeight
    mov dx, ax                  ; dx = height
    mov bx, [marioy]
    sub bx, dx                  ; top pixel row of Mario
    mov cx, [mariox]
    add cx, 2
    push cx
    push bx
    push MODE_SOLID
    call TestPoint
    cmp ax, 0
    jne cdy_bump
    mov cx, [mariox]
    add cx, 13
    push cx
    push bx
    push MODE_SOLID
    call TestPoint
    cmp ax, 0
    je cdy_end
cdy_bump:
    shr bx, 4                   ; bx = map row of the tile he hit
    mov ax, bx
    inc ax
    shl ax, 4                   ; bottom edge of that tile
    add ax, dx                  ; feet = bottom edge + height
    mov [marioy], ax
    mov byte [marioyfrac], 0
    mov word [marioyspeed], 0   ; he starts to fall
    mov cx, [mariox]
    add cx, 8
    shr cx, 4                   ; column under the middle of his head
    push cx
    push bx
    call HitBlock
cdy_end:
    pop dx
    pop cx
    pop bx
    pop ax
    ret

; name:    CheckPitFlag
; purpose: pit: the top of Mario is below the bottom of the map (y >= 192),
;          sets dead = 1. Flag pole: his hitbox overlaps the pole, sets
;          flagtouch = 1 and flagrow = map row of his feet (first time only).
; inputs:  none
; outputs: dead, flagtouch, flagrow
; changes: none
CheckPitFlag:
    push ax
    push bx
    call MarioHeight
    mov bx, [marioy]
    sub bx, ax                  ; top of Mario
    cmp bx, MAP_PX_H
    jl cpf_flag
    mov byte [dead], 1
    mov byte [deathpit], 1
cpf_flag:
    mov bx, [mariox]
    add bx, 2
    push bx
    push MODE_FLAG
    call ScanColumn
    cmp ax, 0
    jne cpf_touch
    mov bx, [mariox]
    add bx, 13
    push bx
    push MODE_FLAG
    call ScanColumn
    cmp ax, 0
    je cpf_end
cpf_touch:
    cmp byte [flagtouch], 0
    jne cpf_end                 ; already touched
    mov byte [flagtouch], 1
    mov ax, [marioy]
    dec ax
    shr ax, 4                   ; map row of Mario's feet
    mov [flagrow], ax
cpf_end:
    pop bx
    pop ax
    ret

; name:    HitBlock
; purpose: Section 5.9. Mario's head hit a tile from below. The working map
;          changes, the original map stays as it is.
;          Brick: Small nothing, Super breaks it (+50).
;          ? coin block: becomes an empty block, coin +200, coins +1.
;          ? mushroom block: becomes an empty block, a mushroom appears.
;          Empty block: nothing.
; inputs:  stack: map column, map row
; outputs: working map, score, coins
; changes: none
HitBlock:
    push bp
    mov bp, sp
    push ax
    push bx
    cmp word [bp+6], MAP_W
    jb _sk8
    jmp hb_end
_sk8:
    cmp word [bp+4], MAP_H
    jb _sk9
    jmp hb_end
_sk9:
    push word [bp+6]
    push word [bp+4]
    call TileIndex
    mov bx, ax
    mov al, [workmap + bx]
    cmp al, T_BRICK
    jne hb_qcoin
    cmp byte [form], 0
    je hb_end                   ; Small Mario: nothing
    mov byte [workmap + bx], T_SKY
    push 50
    call AddScore
    jmp hb_end
hb_qcoin:
    cmp al, T_QCOIN
    jne hb_qmush
    mov byte [workmap + bx], T_EMPTY
    call AddCoin
    jmp hb_end
hb_qmush:
    cmp al, T_QMUSH
    jne hb_end
    mov byte [workmap + bx], T_EMPTY
    push word [bp+6]
    push word [bp+4]
    call SpawnMushroom
hb_end:
    pop bx
    pop ax
    pop bp
    ret 4

; name:    RectOverlap
; purpose: do two rectangles overlap? (used for Mario against enemies,
;          mushrooms and coins)
; inputs:  stack: x1, y1, width1, height1, x2, y2, width2, height2
; outputs: AX = 1 if they overlap, 0 if not
; changes: AX
RectOverlap:
    push bp
    mov bp, sp
    push bx
    mov bx, [bp+18]             ; x1
    mov ax, [bp+10]
    add ax, [bp+6]              ; x2 + width2
    cmp bx, ax
    jge ro_no
    mov bx, [bp+10]             ; x2
    mov ax, [bp+18]
    add ax, [bp+14]             ; x1 + width1
    cmp bx, ax
    jge ro_no
    mov bx, [bp+16]             ; y1
    mov ax, [bp+8]
    add ax, [bp+4]              ; y2 + height2
    cmp bx, ax
    jge ro_no
    mov bx, [bp+8]              ; y2
    mov ax, [bp+16]
    add ax, [bp+12]             ; y1 + height1
    cmp bx, ax
    jge ro_no
    mov ax, 1
    jmp ro_end
ro_no:
    xor ax, ax
ro_end:
    pop bx
    pop bp
    ret 16

; name:    StompOrHurt
; purpose: Section 5.6: it is a stomp if Mario is moving down and in the
;          last frame his feet were above the upper half of the enemy.
;          Otherwise Mario is hurt.
; inputs:  stack: enemy top y, enemy height
; outputs: AX = 1 stomp, 0 hurt
; changes: AX
StompOrHurt:
    push bp
    mov bp, sp
    push bx
    cmp word [marioyspeed], 0
    jle sh_hurt                 ; not moving down
    mov bx, [bp+4]
    shr bx, 1
    add bx, [bp+6]              ; middle of the enemy
    cmp [prevfeety], bx
    jg sh_hurt                  ; feet were already lower than the middle
    mov ax, 1
    jmp sh_end
sh_hurt:
    xor ax, ax
sh_end:
    pop bx
    pop bp
    ret 4

; name:    AddScore
; purpose: add points to the 32 bit score (ADD then ADC), never above 999999
; inputs:  stack: points (a word)
; outputs: score
; changes: none
