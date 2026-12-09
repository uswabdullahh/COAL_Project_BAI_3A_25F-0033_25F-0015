
; ---------------- procedures ----------------

; name:    SetVideoMode
; purpose: set the video mode with BIOS
; inputs:  stack: mode number (13h graphics, 03h text)
; outputs: none
; changes: none
SetVideoMode:
    push bp
    mov bp, sp
    push ax
    mov ax, [bp+4]
    xor ah, ah
    int 10h
    pop ax
    pop bp
    ret 2

; name:    ClearBuffer
; purpose: fill the whole frame buffer with one colour
; inputs:  stack: colour
; outputs: none
; changes: none
; name:    PutPixel
; purpose: draw one pixel in the frame buffer (offset = y*256 + y*64 + x)
; inputs:  stack: x, y, colour (pushed in this order)
; outputs: none
; changes: none
; pixels outside the screen are not drawn
PutPixel:
    push bp
    mov bp, sp
    push ax
    push bx
    push di
    push es
    mov ax, [bp+8]              ; x
    cmp ax, SCREEN_W
    jae pp_end
    mov bx, [bp+6]              ; y
    cmp bx, SCREEN_H
    jae pp_end
    mov di, bx
    shl di, 8                   ; y * 256
    shl bx, 6                   ; y * 64
    add di, bx
    add di, ax                  ; + x
    mov es, [frameseg]
    mov al, [bp+4]
    mov [es:di], al
pp_end:
    pop es
    pop di
    pop bx
    pop ax
    pop bp
    ret 6

; name:    FillRect
; purpose: draw a filled rectangle in the frame buffer
; inputs:  stack: x, y, width, height, colour (pushed in this order)
; outputs: none
; changes: none
; x and y can be negative, the part outside the screen is cut off
FillRect:
    push bp
    mov bp, sp
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    push es
    mov bx, [bp+12]             ; x
    mov dx, [bp+10]             ; y
    mov cx, [bp+8]              ; width
    mov si, [bp+6]              ; height

    cmp bx, 0                   ; cut the left side
    jge fr_xok1
    add cx, bx
    xor bx, bx
fr_xok1:
    mov ax, bx                  ; cut the right side
    add ax, cx
    cmp ax, SCREEN_W
    jle fr_xok2
    mov cx, SCREEN_W
    sub cx, bx
fr_xok2:
    cmp cx, 0
    jg _sk0
    jmp fr_end
_sk0:

    cmp dx, 0                   ; cut the top
    jge fr_yok1
    add si, dx
    xor dx, dx
fr_yok1:
    mov ax, dx                  ; cut the bottom
    add ax, si
    cmp ax, SCREEN_H
    jle fr_yok2
    mov si, SCREEN_H
    sub si, dx
fr_yok2:
    cmp si, 0
    jle fr_end

    mov di, dx
    shl di, 8                   ; y * 256
    shl dx, 6                   ; y * 64
    add di, dx
    add di, bx                  ; + x
    mov es, [frameseg]
    mov al, [bp+4]
    cld
fr_row:
    push cx
    rep stosb
    pop cx
    add di, SCREEN_W
    sub di, cx                  ; go to the start of the next row
    dec si
    jnz fr_row
fr_end:
    pop es
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    pop bp
    ret 10

; name:    DrawRectList
; purpose: draw a list of rectangles (x, y, w, h, colour) ending with 0FFh
; inputs:  stack: screen x, screen y, address of the list
; outputs: none
; changes: none
DrawRectList:
    push bp
    mov bp, sp
    push ax
    push si
    mov si, [bp+4]
drl_next:
    mov al, [si]
    cmp al, 0FFh
    je drl_end
    xor ah, ah
    add ax, [bp+8]              ; x + screen x
    push ax
    mov al, [si+1]
    xor ah, ah
    add ax, [bp+6]              ; y + screen y
    push ax
    mov al, [si+2]
    xor ah, ah
    push ax                     ; width
    mov al, [si+3]
    xor ah, ah
    push ax                     ; height
    mov al, [si+4]
    xor ah, ah
    push ax                     ; colour
    call FillRect
    add si, 5
    jmp drl_next
drl_end:
    pop si
    pop ax
    pop bp
    ret 6

DrawColorBar:
    push ax
    push bx
    push 0
    push 0
    push SCREEN_W
    push 16
    push C_BLACK
    call FillRect
    xor bx, bx
cb_loop:
    mov ax, bx
    shl ax, 5                   ; bx * 32
    add ax, 8
    push ax                     ; x
    push 3                      ; y
    push 24                     ; width
    push 10                     ; height
    mov al, [testcolors + bx]
    xor ah, ah
    push ax                     ; colour
    call FillRect
    inc bx
    cmp bx, 9
    jb cb_loop
    pop bx
    pop ax
    ret

; name:    InitFont
; purpose: get the address of the 8 x 8 letter shapes stored in the BIOS
; inputs:  none
; outputs: fontseg and fontoff are filled
; changes: none
DrawFrame:
    push bp
    mov bp, sp
    push ax
    push word [bp+12]
    push word [bp+10]
    push word [bp+8]
    push 2
    push word [bp+4]
    call FillRect               ; top
    push word [bp+12]
    mov ax, [bp+10]
    add ax, [bp+6]
    sub ax, 2
    push ax
    push word [bp+8]
    push 2
    push word [bp+4]
    call FillRect               ; bottom
    push word [bp+12]
    push word [bp+10]
    push 2
    push word [bp+6]
    push word [bp+4]
    call FillRect               ; left
    mov ax, [bp+12]
    add ax, [bp+8]
    sub ax, 2
    push ax
    push word [bp+10]
    push 2
    push word [bp+6]
    push word [bp+4]
    call FillRect               ; right
    pop ax
    pop bp
    ret 10

; name:    DrawTitle
; purpose: title screen: brick border, name, menu with highlight, ground
;          with Mario and a Goomba, team names
; inputs:  none (uses menusel)
; outputs: none
; changes: none
