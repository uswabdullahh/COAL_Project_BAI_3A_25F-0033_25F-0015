AddCoin:
    push 200
    call AddScore
    inc word [coins]
    cmp word [coins], COIN_LIFE
    jb addcoin_end
    mov word [coins], 0
    call AddLife
addcoin_end:
    ret

; name:    TileIndex
; purpose: position of a tile in the map table: row * 60 + column
; inputs:  stack: map column, map row
; outputs: AX = index
; changes: AX
TileIndex:
    push bp
    mov bp, sp
    push bx
    mov ax, [bp+4]              ; row
    mov bx, ax
    shl ax, 6                   ; row * 64
    shl bx, 2                   ; row * 4
    sub ax, bx                  ; row * 60
    add ax, [bp+6]              ; + column
    pop bx
    pop bp
    ret 4

; name:    SpawnMushroom
; purpose: put a mushroom on top of the block that was hit. It uses a free
;          record of the enemy table (nothing happens if there is none).
; inputs:  stack: map column, map row of the block
; outputs: enemy table
; changes: none
SpawnMushroom:
    push bp
    mov bp, sp
    push ax
    push si
    xor si, si
sm_find:
    cmp byte [enemies + si + E_TYPE], 0
    je sm_slot
    add si, ENEMY_SIZE
    cmp si, ENEMY_SIZE * ENEMY_SLOTS
    jb sm_find
    jmp sm_end
sm_slot:
    mov byte [enemies + si + E_TYPE], ET_MUSHROOM
    mov byte [enemies + si + E_STATE], ES_WALK
    mov ax, [bp+6]
    shl ax, 4                   ; column * 16
    mov [enemies + si + E_X], ax
    mov ax, [bp+4]
    dec ax                      ; the row above the block
    shl ax, 4
    mov [enemies + si + E_Y], ax
    mov byte [enemies + si + E_XFRAC], 0
    mov byte [enemies + si + E_YFRAC], 0
    mov word [enemies + si + E_SPEED], MUSHROOM_SPEED
    mov byte [enemies + si + E_DIR], 0
    mov word [enemies + si + E_TIMER], 0
    mov word [enemies + si + E_YSPEED], 0
sm_end:
    pop si
    pop ax
    pop bp
    ret 4

; name:    EnemyMushroom
; purpose: the mushroom moves right at 1 pixel a frame, turns round at walls
;          and falls with gravity. It is removed in UpdateOneEnemy when it
;          falls into a pit or leaves the screen on the left.
; inputs:  stack: offset of the enemy record
; outputs: enemy record
; changes: none
EnemyMushroom:
    push bp
    mov bp, sp
    push ax
    push bx
    push cx
    push dx
    mov bx, [bp+4]
    mov ax, [enemies + bx + E_X]
    mov [eoldx], ax
    mov al, [enemies + bx + E_XFRAC]
    mov [eoldfrac], al
    push bx
    call EnemyMove
    mov cx, [enemies + bx + E_X]
    cmp byte [enemies + bx + E_DIR], 0
    jne emu_front
    add cx, 15
emu_front:
    mov dx, [enemies + bx + E_Y]
    add dx, 8
    push cx
    push dx
    push MODE_SOLID
    call TestPoint
    cmp ax, 0
    je emu_fall
    mov ax, [eoldx]             ; wall: go back and turn round
    mov [enemies + bx + E_X], ax
    mov al, [eoldfrac]
    mov [enemies + bx + E_XFRAC], al
    xor byte [enemies + bx + E_DIR], 1
emu_fall:
    push bx
    call EnemyFall
    pop dx
    pop cx
    pop bx
    pop ax
    pop bp
    ret 2

; name:    CollectMushroom
; purpose: Mario touches a mushroom: +1000 and the mushroom is removed.
;          Small becomes Super (HP 2). If he is already Super nothing else
;          changes. His feet stay where they are (marioy is the feet).
; inputs:  stack: offset of the enemy record
; outputs: score, form, health, enemy table
; changes: none
CollectMushroom:
    push bp
    mov bp, sp
    push bx
    mov bx, [bp+4]
    mov byte [enemies + bx + E_TYPE], 0
    push 1000
    call AddScore
    cmp byte [form], 0
    jne cm_end
    mov byte [form], 1
    mov word [health], 2
cm_end:
    pop bx
    pop bp
    ret 2

; name:    CollectCoins
; purpose: collect every coin tile that Mario's hitbox overlaps: +200,
;          coins + 1, the tile becomes sky in the working map
; inputs:  none
; outputs: workmap, score, coins
; changes: none
CollectCoins:
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    mov di, [marioy]
    dec di                      ; bottom pixel row of Mario
    cmp di, MAP_PX_H
    jb _sk15
    jmp cc_end   ; below the map (or above it): nothing
_sk15:
    shr di, 4                   ; bottom tile row
    call MarioHeight
    mov dx, [marioy]
    sub dx, ax                  ; top pixel row
    cmp dx, 0
    jge cc_top
    xor dx, dx
cc_top:
    shr dx, 4                   ; top tile row
    mov bx, [mariox]
    add bx, 2
    shr bx, 4                   ; left tile column
    mov si, [mariox]
    add si, 13
    shr si, 4                   ; right tile column
cc_row:
    mov cx, bx
cc_col:
    push cx
    push dx
    call TileIndex
    push bx
    mov bx, ax
    cmp byte [workmap + bx], T_COIN
    jne cc_nocoin
    mov byte [workmap + bx], T_SKY
    pop bx
    call AddCoin
    jmp cc_next
cc_nocoin:
    pop bx
cc_next:
    inc cx
    cmp cx, si
    jle cc_col
    inc dx
    cmp dx, di
    jle cc_row
cc_end:
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret

; name:    ToggleForm
; purpose: test only (key S): switch between Small and Super Mario.
;          The feet stay where they are because marioy is the feet position
; inputs:  none
; outputs: form and health change
; changes: none
ToggleForm:
    cmp byte [form], 0
    jne tf_small
    mov byte [form], 1
    mov word [health], 2
    ret
tf_small:
    mov byte [form], 0
    mov word [health], 1
    ret

; name:    ResetLevelState
; purpose: put Mario, the camera and the clock back to the level start
; inputs:  none
; outputs: variables are reset
; changes: none
