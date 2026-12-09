; ---------------- sprites ----------------
; every sprite is 16 pixels wide, one character per pixel.
; . is transparent. 0-9 and A-F are the colour numbers 0 to 15
; (colour 0 is transparent, so dark grey 8 is used for black parts).
; 4 red  1 blue  6 brown  C skin  8 dark grey  F white
; E yellow  A light green  2 green
; InitSprites turns the characters into colour numbers.
; a sprite is 16 rows (Super Mario is 32 rows).
sprites_begin:
spr_small_stand:
    db '....44444.......'
    db '...444444444....'
    db '...666CC8C......'
    db '..6C6CCC8CCC....'
    db '..6C66CCC8CCC...'
    db '..666CCCC8888...'
    db '....CCCCCCC.....'
    db '...4414444......'
    db '..44414414444...'
    db '.444411111144...'
    db '.CC4E1111E4CC...'
    db '.CCC111111CCC...'
    db '..11111111111...'
    db '..1111...1111...'
    db '.666......666...'
    db '6666......6666..'
spr_small_run:
    db '....44444.......'
    db '...444444444....'
    db '...666CC8C......'
    db '..6C6CCC8CCC....'
    db '..6C66CCC8CCC...'
    db '..666CCCC8888...'
    db '....CCCCCCC.....'
    db '...4414444......'
    db '..44414414444...'
    db '.444411111144...'
    db '.CC4E1111E4CC...'
    db '.CCC111111CCC...'
    db '..11111111111...'
    db '.666111..11.....'
    db '6666.....1666...'
    db '666.......666...'
spr_small_jump:
    db '....44444.......'
    db '...444444444....'
    db '...666CC8C......'
    db '..6C6CCC8CCC....'
    db '..6C66CCC8CCC...'
    db '..666CCCC8888...'
    db '....CCCCCCC.....'
    db '...4414444......'
    db '..44414414444...'
    db 'CC.444111144.CC.'
    db 'CC.4E1111E4..C..'
    db '...111111111....'
    db '.11111111111....'
    db '.1111....1111...'
    db '666.......666...'
    db '666......6666...'
spr_super_stand:
    db '....44444.......'
    db '...444444444....'
    db '...666CC8C......'
    db '..6C6CCC8CCC....'
    db '..6C66CCC8CCC...'
    db '..666CCCC8888...'
    db '....CCCCCCC.....'
    db '...4414444......'
    db '..44414414444...'
    db '.444411111144...'
    db '.444411111144...'
    db '.CC4E1111E4CC...'
    db '.CCC111111CCC...'
    db '.CCC111111CCC...'
    db '..11111111111...'
    db '..11111111111...'
    db '..11111111111...'
    db '..11111111111...'
    db '..1111...1111...'
    db '..1111...1111...'
    db '..1111...1111...'
    db '..1111...1111...'
    db '..1111...1111...'
    db '..1111...1111...'
    db '..1111...1111...'
    db '..1111...1111...'
    db '..1111...1111...'
    db '..1111...1111...'
    db '.666......666...'
    db '6666.....6666...'
    db '6666.....6666...'
    db '6666.....6666...'
spr_super_run:
    db '....44444.......'
    db '...444444444....'
    db '...666CC8C......'
    db '..6C6CCC8CCC....'
    db '..6C66CCC8CCC...'
    db '..666CCCC8888...'
    db '....CCCCCCC.....'
    db '...4414444......'
    db '..44414414444...'
    db '.444411111144...'
    db '.444411111144...'
    db '.CC4E1111E4CC...'
    db '.CCC111111CCC...'
    db '.CCC111111CCC...'
    db '..11111111111...'
    db '..11111111111...'
    db '..11111111111...'
    db '..11111111111...'
    db '..11111111111...'
    db '..11111111111...'
    db '..11111111111...'
    db '..11111111111...'
    db '..11111111111...'
    db '.1111111..1111..'
    db '.1111.....1111..'
    db '1111......1111..'
    db '1111.......1111.'
    db '111.........111.'
    db '111.........111.'
    db '1111........1111'
    db '666.........666.'
    db '666.........666.'
spr_super_jump:
    db '....44444.......'
    db '...444444444....'
    db '...666CC8C......'
    db '..6C6CCC8CCC....'
    db '..6C66CCC8CCC...'
    db '..666CCCC8888...'
    db '....CCCCCCC.....'
    db '...4414444......'
    db '..44414414444...'
    db '.444411111144...'
    db 'CC.444111144.CC.'
    db 'CC.4E1111E4..C..'
    db 'CC.111111111....'
    db '.CCC111111CCC...'
    db '..11111111111...'
    db '..11111111111...'
    db '..11111111111...'
    db '..11111111111...'
    db '..11111111111...'
    db '..1111....1111..'
    db '..1111....1111..'
    db '..1111....1111..'
    db '..1111....1111..'
    db '..1111....1111..'
    db '..1111....1111..'
    db '.1111......1111.'
    db '.1111......1111.'
    db '.1111......1111.'
    db '666........666..'
    db '666........666..'
    db '666........666..'
    db '666.......6666..'
spr_goomba:
    db '................'
    db '................'
    db '................'
    db '......6666......'
    db '....66666666....'
    db '...6666666666...'
    db '..666666666666..'
    db '.66F8F6666F8F66.'
    db '.66F8F6666F8F66.'
    db '.66666666666666.'
    db '.66666666666666.'
    db '..666FFFFFF666..'
    db '....FFFFFFFF....'
    db '....FFFFFFFF....'
    db '..8888....8888..'
    db '.888888..888888.'
spr_goomba_flat:
    db '................'
    db '................'
    db '................'
    db '................'
    db '................'
    db '................'
    db '................'
    db '................'
    db '................'
    db '................'
    db '....66666666....'
    db '..666666666666..'
    db '.66F8F6666F8F66.'
    db '.66666666666666.'
    db '..FFFFFFFFFFFF..'
    db '.888888..888888.'
spr_koopa:
    db '................'
    db '................'
    db '................'
    db '.....EEEE.......'
    db '.....E8EE.......'
    db '.....EEEEE......'
    db '....EEEE........'
    db '...22AAAA22.....'
    db '..2AAA22AAA2....'
    db '..2AA2222AA2.E..'
    db '..2AAA22AAA2EE..'
    db '..22AAAAAA22E...'
    db '...22222222.....'
    db '..EEEEEEEEEE....'
    db '..EE.EEEE.EE....'
    db '.888.8888.888...'
spr_shell:
    db '................'
    db '................'
    db '................'
    db '................'
    db '................'
    db '................'
    db '....22222222....'
    db '..222AAAAAA222..'
    db '.22AA2AAAA2AA22.'
    db '.2AAA2AAAA2AAA2.'
    db '.22AA2AAAA2AA22.'
    db '..222AAAAAA222..'
    db '..FFFFFFFFFFFF..'
    db '.FFFFFFFFFFFFFF.'
    db '..FFFFFFFFFFFF..'
    db '...888....888...'
spr_mushroom:
    db '................'
    db '................'
    db '................'
    db '....44444444....'
    db '..444FF44FF444..'
    db '.44FFFF44FFFF44.'
    db '.44FFFF44FFFF44.'
    db '4444FF4444FF4444'
    db '4444444444444444'
    db '.44444444444444.'
    db '..444444444444..'
    db '....FFFFFFFF....'
    db '...FFF8FF8FFF...'
    db '...FFF8FF8FFF...'
    db '...FFFFFFFFFF...'
    db '....FFFFFFFF....'
spr_coin:
    db '................'
    db '......EEEE......'
    db '.....EEEEEE.....'
    db '....EEEEEEEE....'
    db '....EEE66EEE....'
    db '...EEEE66EEEE...'
    db '...EEEE66EEEE...'
    db '...EEEE66EEEE...'
    db '...EEEE66EEEE...'
    db '...EEEE66EEEE...'
    db '...EEEE66EEEE...'
    db '....EEE66EEE....'
    db '....EEEEEEEE....'
    db '.....EEEEEE.....'
    db '......EEEE......'
    db '................'
sprites_end:
InitSprites:
    push ax
    push cx
    push si
    mov si, sprites_begin
    mov cx, sprites_end - sprites_begin
isp_loop:
    mov al, [si]
    cmp al, '.'
    jne isp_hex
    xor al, al
    jmp isp_store
isp_hex:
    sub al, '0'
    cmp al, 9
    jbe isp_store
    sub al, 7                   ; 'A' becomes 10, 'F' becomes 15
isp_store:
    mov [si], al
    inc si
    loop isp_loop
    pop si
    pop cx
    pop ax
    ret

; name:    DrawSprite
; purpose: draw a sprite in the frame buffer, colour 0 is not drawn
; inputs:  stack: x, y, address of the sprite, flags (pushed in this order)
;          flags: bit 0 = mirror (face left), bit 1 = 32 rows high,
;                 bit 2 = blink (not drawn on every second frame)
; outputs: none
; changes: none
; x and y can be negative, every pixel outside the screen is skipped
DrawSprite:
    push bp
    mov bp, sp
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    push es
    test word [bp+4], 4        ; blink flag
    jz ds_go
    test word [tickcount], 1
    jz ds_go
    jmp ds_end                 ; odd frame: draw nothing
ds_go:
    mov es, [frameseg]
    mov dx, 16                 ; number of rows
    test word [bp+4], 2
    jz ds_height
    mov dx, 32
ds_height:
    mov si, [bp+6]             ; start of the current row of the sprite
    mov bx, [bp+8]             ; screen y of the current row
ds_row:
    cmp bx, SCREEN_H
    jb _sk4
    jmp ds_nextrow   ; row is outside the screen
_sk4:
    mov di, bx
    shl di, 8
    mov ax, bx
    shl ax, 6
    add di, ax                 ; di = y * 320
    xor cx, cx                 ; column 0 to 15
ds_col:
    mov ax, [bp+10]
    add ax, cx                 ; screen x
    cmp ax, SCREEN_W
    jae ds_nextcol             ; pixel is outside the screen
    push di
    add di, ax                 ; offset in the frame buffer
    push si
    test word [bp+4], 1
    jz ds_normal
    add si, 15                 ; mirrored: read the row from the right
    sub si, cx
    jmp ds_fetch
ds_normal:
    add si, cx
ds_fetch:
    mov al, [si]
    pop si
    cmp al, 0
    je ds_nowrite
    mov [es:di], al
ds_nowrite:
    pop di
ds_nextcol:
    inc cx
    cmp cx, 16
    jae _sk5
    jmp ds_col
_sk5:
ds_nextrow:
    add si, 16
    inc bx
    dec dx
    jz ds_end
    jmp ds_row
ds_end:
    pop es
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    pop bp
    ret 8

; name:    DrawChar
; purpose: draw one 8 x 8 letter or digit
; inputs:  stack: x, y, ASCII code, colour (pushed in this order)
; outputs: none
; changes: none
