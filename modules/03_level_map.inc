; ---------------- level map ----------------
; written as characters so the level can be read in the file.
; 0 sky  1 ground  2 brick  3 ?coin  4 ?mushroom  5 empty block
; 6 7 8 9 pipe (top left, top right, bottom left, bottom right)
; A stair  B coin  C pole  D flag base  E pole top  F castle
; (codes 0 to 12 are the same as Appendix A.2, 13 to 15 are extra)
; InitLevel turns the characters into tile codes.
; each row is 60 columns, written as 6 pieces of 10
origmap:
    db '0000000000','0000000000','0000000000','0000000000','0000000000','0000000000'   ; row 0 (hud)
    db '0000000000','0000000000','0000000000','0000000000','0000000000','0000000000'   ; row 1
    db '0000000000','0000000000','0000000000','0000000000','0000000000','000000E000'   ; row 2
    db '0000000000','0000000000','0000000000','0000000000','0000000000','000000C000'   ; row 3
    db '0000000000','0000000000','0000000000','000000BBB0','0000000000','000000C000'   ; row 4
    db '0000000000','0000000000','0000000003','0000000000','0000000000','000000C000'   ; row 5
    db '0000000000','4000030000','2232200000','0000224200','0000000000','0000A0C000'   ; row 6
    db '0000000000','0000000000','0000000000','0BBB000000','06700BB000','000AA0C0FF'   ; row 7
    db '0000000000','00000000BB','0000006700','0000000000','0890000000','00AAA0C0FF'   ; row 8
    db '0000000000','0000000000','0000008900','0000000000','0890000000','0AAAA0D0FF'   ; row 9
    db '1111111111','1111111111','1111111111','1000111111','1111100111','1111111111'   ; row 10
    db '1111111111','1111111111','1111111111','1000111111','1111100111','1111111111'   ; row 11

workmap:      times MAP_SIZE db 0

; ---------------- tile pictures ----------------
; each picture is a list of rectangles: x, y, width, height, colour
; the list ends with 0FFh. coordinates are inside the 16 x 16 tile.
; these are simple placeholders, change them to your own artwork.
tilelist:
    dw art_sky, art_ground, art_brick, art_q, art_q, art_empty
    dw art_ptl, art_ptr, art_pbl, art_pbr
    dw art_stair, art_coin, art_pole, art_stair, art_poletop, art_castle

art_sky:
    db 0FFh

art_ground:
    db 0,0,16,16,C_BROWN
    db 0,0,16,4,C_GREEN
    db 0FFh

art_brick:
    db 0,0,16,16,C_RED
    db 0,5,16,1,C_BLACK
    db 0,10,16,1,C_BLACK
    db 0,15,16,1,C_BLACK
    db 7,0,1,5,C_BLACK
    db 3,6,1,4,C_BLACK
    db 11,6,1,4,C_BLACK
    db 7,11,1,4,C_BLACK
    db 0FFh

art_q:
    db 0,0,16,16,C_BROWN
    db 1,1,14,14,C_YELLOW
    db 5,3,6,2,C_BLACK
    db 4,5,2,2,C_BLACK
    db 9,5,2,3,C_BLACK
    db 7,8,4,2,C_BLACK
    db 7,10,2,2,C_BLACK
    db 7,13,2,2,C_BLACK
    db 0FFh

art_empty:
    db 0,0,16,16,C_BROWN
    db 0,0,16,1,C_BLACK
    db 0,15,16,1,C_BLACK
    db 0,0,1,16,C_BLACK
    db 15,0,1,16,C_BLACK
    db 0FFh

art_ptl:
    db 0,0,16,16,C_BLACK
    db 1,1,15,14,C_LGREEN
    db 3,2,2,12,C_WHITE
    db 0FFh

art_ptr:
    db 0,0,16,16,C_BLACK
    db 0,1,15,14,C_GREEN
    db 0FFh

art_pbl:
    db 1,0,15,16,C_LGREEN
    db 1,0,1,16,C_BLACK
    db 4,0,2,16,C_WHITE
    db 0FFh

art_pbr:
    db 0,0,15,16,C_GREEN
    db 14,0,1,16,C_BLACK
    db 0FFh

art_coin:
    db 6,2,4,12,C_YELLOW
    db 4,4,8,8,C_YELLOW
    db 7,5,2,6,C_BROWN
    db 0FFh

art_stair:
    db 0,0,16,16,C_BLACK
    db 1,1,14,14,C_GRAY
    db 0FFh

art_pole:
    db 7,0,2,16,C_GREEN
    db 0FFh

art_poletop:
    db 7,6,2,10,C_GREEN
    db 5,2,6,6,C_LGREEN
    db 0FFh

art_castle:
    db 0,0,16,16,C_RED
    db 0,7,16,1,C_BLACK
    db 0FFh

art_heart_full:
    db 1,0,2,1,C_LRED
    db 4,0,2,1,C_LRED
    db 0,1,7,2,C_LRED
    db 1,3,5,1,C_LRED
    db 2,4,3,1,C_LRED
    db 3,5,1,1,C_LRED
    db 0FFh

art_heart_empty:
    db 1,0,2,1,C_GRAY
    db 4,0,2,1,C_GRAY
    db 0,1,7,2,C_GRAY
    db 1,3,5,1,C_GRAY
    db 2,4,3,1,C_GRAY
    db 3,5,1,1,C_GRAY
    db 0FFh

; name:    DrawTile
; purpose: draw one 16 x 16 tile
; inputs:  stack: tile code, screen x, screen y
; outputs: none
; changes: none
DrawTile:
    push bp
    mov bp, sp
    push bx
    push si
    mov bx, [bp+8]              ; tile code
    cmp bx, TILE_COUNT
    jae dt_end
    shl bx, 1                   ; table of words
    mov si, [tilelist + bx]
    push word [bp+6]
    push word [bp+4]
    push si
    call DrawRectList
dt_end:
    pop si
    pop bx
    pop bp
    ret 6

; name:    GetTile
; purpose: find the tile code at a pixel position of the level
; inputs:  stack: pixel x, pixel y (world position)
; outputs: AX = tile code (sky if outside the map)
; changes: AX
GetTile:
    push bp
    mov bp, sp
    push bx
    push dx
    mov bx, [bp+6]              ; pixel x
    cmp bx, MAP_PX_W
    jae gt_sky
    mov ax, [bp+4]              ; pixel y
    cmp ax, MAP_PX_H
    jae gt_sky
    shr bx, 4                   ; column
    shr ax, 4                   ; row
    mov dx, ax
    shl ax, 6                   ; row * 64
    shl dx, 2                   ; row * 4
    sub ax, dx                  ; row * 60
    add bx, ax                  ; + column
    mov al, [workmap + bx]
    xor ah, ah
    jmp gt_end
gt_sky:
    mov ax, T_SKY
gt_end:
    pop dx
    pop bx
    pop bp
    ret 4

; name:    InitLevel
; purpose: change the characters of origmap into tile codes
; inputs:  none
; outputs: origmap holds tile codes
; changes: none
InitLevel:
    push ax
    push cx
    push si
    mov si, origmap
    mov cx, MAP_SIZE
il_loop:
    mov al, [si]
    sub al, '0'
    cmp al, 9
    jbe il_store
    sub al, 7                   ; 'A' becomes 10, 'F' becomes 15
il_store:
    mov [si], al
    inc si
    loop il_loop
    pop si
    pop cx
    pop ax
    ret

; name:    ResetMap
; purpose: copy the original map over the working map
; inputs:  none
; outputs: workmap is the same as origmap
; changes: none
ResetMap:
    push ax
    push cx
    push si
    push di
    push es
    mov ax, ds
    mov es, ax
    mov si, origmap
    mov di, workmap
    mov cx, MAP_SIZE
    cld
    rep movsb
    pop es
    pop di
    pop si
    pop cx
    pop ax
    ret

; name:    DrawMap
; purpose: draw the visible part of the working map (rows 1 to 11)
; inputs:  stack: camera x
; outputs: none
; changes: none
; first column = camera / 16, it starts at screen x = -(camera mod 16)
DrawMap:
    push bp
    mov bp, sp
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    mov ax, [bp+4]
    mov si, ax
    shr si, 4                   ; first column
    and ax, 15
    neg ax
    mov di, ax                  ; screen x of the first column
    mov dx, 1                   ; row (row 0 is the hud)
dm_row:
    xor cx, cx                  ; column counter 0 to 20
dm_col:
    mov ax, si
    add ax, cx                  ; map column
    cmp ax, MAP_W
    jb _sk1
    jmp dm_nextrow
_sk1:
    mov bx, dx
    shl bx, 6                   ; row * 64
    push ax
    mov ax, dx
    shl ax, 2                   ; row * 4
    sub bx, ax                  ; row * 60
    pop ax
    add bx, ax                  ; + column
    mov al, [workmap + bx]
    xor ah, ah
    cmp ax, T_SKY
    je dm_skip
    push ax                     ; tile code
    mov ax, cx
    shl ax, 4
    add ax, di
    push ax                     ; screen x
    mov ax, dx
    shl ax, 4
    push ax                     ; screen y
    call DrawTile
dm_skip:
    inc cx
    cmp cx, 21
    jae _sk2
    jmp dm_col
_sk2:
dm_nextrow:
    inc dx
    cmp dx, MAP_H
    jae _sk3
    jmp dm_row
_sk3:
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    pop bp
    ret 2

; name:    DrawColorBar
; purpose: test bar, black strip with one square for every game colour
; inputs:  none
; outputs: none
; changes: none
