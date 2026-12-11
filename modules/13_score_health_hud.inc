InitFont:
    push ax
    push bx
    push cx
    push dx
    push bp
    push es
    mov ax, 1130h
    mov bh, 3
    int 10h
    mov [fontseg], es
    mov [fontoff], bp
    pop es
    pop bp
    pop dx
    pop cx
    pop bx
    pop ax
    ret

; name:    InitSprites
; purpose: change the characters of the sprite data into colour numbers
; inputs:  none
; outputs: sprite data holds colour numbers
; changes: none
DrawChar:
    push bp
    mov bp, sp
    push ax
    push bx
    push cx
    push dx
    push si
    push es
    mov es, [fontseg]
    mov ax, [bp+6]
    xor ah, ah
    shl ax, 3                  ; 8 bytes for every character
    add ax, [fontoff]
    mov si, ax
    xor bx, bx                 ; row 0 to 7
ch_row:
    mov dl, [es:si+bx]         ; the 8 pixels of this row
    xor cx, cx                 ; column 0 to 7
ch_col:
    test dl, 80h
    jz ch_next
    mov ax, [bp+10]
    add ax, cx
    push ax                    ; x
    mov ax, [bp+8]
    add ax, bx
    push ax                    ; y
    push word [bp+4]           ; colour
    call PutPixel
ch_next:
    shl dl, 1
    inc cx
    cmp cx, 8
    jb ch_col
    inc bx
    cmp bx, 8
    jb ch_row
    pop es
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    pop bp
    ret 8

; name:    DrawText
; purpose: draw a text that ends with a zero byte
; inputs:  stack: x, y, address of the text, colour
; outputs: none
; changes: none
DrawText:
    push bp
    mov bp, sp
    push ax
    push bx
    push si
    mov si, [bp+6]
    mov bx, [bp+10]            ; current x
txt_loop:
    mov al, [si]
    cmp al, 0
    je txt_end
    xor ah, ah
    push bx
    push word [bp+8]
    push ax
    push word [bp+4]
    call DrawChar
    add bx, 8
    inc si
    jmp txt_loop
txt_end:
    pop si
    pop bx
    pop ax
    pop bp
    ret 8

; name:    ToDecimal
; purpose: turn a 32 bit number into decimal digits (text in numbuf).
;          The number is divided by 10 again and again. Every remainder is
;          pushed on the stack, then popped in reverse order, so the most
;          significant digit comes out first.
;          32 bit / 10 is done in two DIV steps: the high word first, then
;          the low word together with the remainder of the first step.
; inputs:  stack: low word, high word, number of digits (1 to 6)
; outputs: numbuf = the digits (zero padded) and a 0 at the end
; changes: none
ToDecimal:
    push bp
    mov bp, sp
    push ax
    push bx
    push cx
    push dx
    push si
    push di
    mov bx, [bp+8]             ; low word
    mov si, [bp+6]             ; high word
    mov cx, [bp+4]             ; number of digits
    mov di, cx
td_div:
    mov ax, si
    xor dx, dx
    div word [ten]             ; high word / 10
    mov si, ax
    mov ax, bx
    div word [ten]             ; (remainder:low word) / 10
    mov bx, ax
    add dl, '0'                ; DX = remainder = one digit
    push dx
    loop td_div
    mov bx, numbuf
    mov cx, di
td_pop:
    pop dx
    mov [bx], dl
    inc bx
    loop td_pop
    mov byte [bx], 0
    pop di
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    pop bp
    ret 6

; name:    DrawNumber
; purpose: draw a number with a fixed count of digits (zero padded)
; inputs:  stack: x, y, value, number of digits (1 to 6), colour
; outputs: none
; changes: none
DrawNumber:
    push bp
    mov bp, sp
    push word [bp+8]           ; low word = the value
    push 0                     ; high word
    push word [bp+6]           ; digits
    call ToDecimal
    push word [bp+12]
    push word [bp+10]
    push numbuf
    push word [bp+4]
    call DrawText
    pop bp
    ret 10

; name:    DrawScore
; purpose: draw the 32 bit score as 6 digits
; inputs:  stack: x, y
; outputs: none
; changes: none
DrawScore:
    push bp
    mov bp, sp
    push word [score]          ; low word
    push word [score + 2]      ; high word
    push 6
    call ToDecimal
    push word [bp+6]
    push word [bp+4]
    push numbuf
    push C_WHITE
    call DrawText
    pop bp
    ret 4

AddScore:
    push bp
    mov bp, sp
    push ax
    mov ax, [bp+4]
    add [score], ax
    adc word [score + 2], 0
    cmp word [score + 2], 0Fh   ; 999999 = 000F423Fh
    jb as_end
    ja as_clamp
    cmp word [score], 423Fh
    jbe as_end
as_clamp:
    mov word [score + 2], 0Fh
    mov word [score], 423Fh
as_end:
    pop ax
    pop bp
    ret 2

; name:    AddLife
; purpose: one more life, never more than MAX_LIVES
; inputs:  none
; outputs: lives
; changes: none
AddLife:
    cmp word [lives], MAX_LIVES
    jae addlife_end
    inc word [lives]
addlife_end:
    ret

; name:    StompScore
; purpose: points for one stomp from the stomp chain table. The chain
;          counter is the index. The 11th stomp gives a life.
; inputs:  none
; outputs: score or lives, stompchain goes up
; changes: none
StompScore:
    push ax
    push bx
    mov bx, [stompchain]
    cmp bx, 10
    jae ss_life
    shl bx, 1                   ; table of words
    push word [stomppoints + bx]
    call AddScore
    jmp ss_inc
ss_life:
    call AddLife
ss_inc:
    cmp word [stompchain], 20
    jae ss_end
    inc word [stompchain]
ss_end:
    pop bx
    pop ax
    ret

; name:    HurtMario
; purpose: Section 5.7. Nothing while invulnerable. Super becomes Small and
;          blinks for 2 seconds. Small dies (dead = 1).
; inputs:  none
; outputs: form, health, invulntimer, dead
; changes: none
HurtMario:
    cmp word [invulntimer], 0
    jne hm_end
    cmp byte [form], 0
    jne hm_super
    mov byte [dead], 1
    ret
hm_super:
    mov byte [form], 0
    mov word [health], 1
    mov word [invulntimer], INVULN_TIME
hm_end:
    ret

; name:    UpdateInvuln
; purpose: lower the invulnerability timer by 1 every frame
; inputs:  none
; outputs: invulntimer
; changes: none
UpdateInvuln:
    cmp word [invulntimer], 0
    je ui_end
    dec word [invulntimer]
ui_end:
    ret

; name:    BounceMario
; purpose: Mario bounces up after a stomp. His feet go on top of the enemy.
;          Space held gives a higher bounce through the jump cut-off rule.
; inputs:  stack: y of the top of the enemy
; outputs: marioy, marioyspeed, onground
; changes: none
; name:    DrawMario
; purpose: draw Mario at screen x = world x - camera x. The picture depends on
;          Small / Super, on the ground or in the air, and on running. The top
;          of the sprite is the feet position minus the height.
; inputs:  none
; outputs: none (draws into the frame buffer)
; changes: none
DrawMario:
    push ax
    push bx
    push cx
    push dx
    push si
    cmp byte [mariohidden], 0
    je _sk16
    jmp mar_end
_sk16:
    mov bx, [mariox]
    sub bx, [camerax]           ; screen x
    cmp bx, -16
    jg _sk17
    jmp mar_end   ; draw only if -16 < screen x < 320
_sk17:
    cmp bx, SCREEN_W
    jl _sk18
    jmp mar_end
_sk18:

    xor ax, ax                  ; pose 0 = stand
    cmp byte [onground], 0
    jne mar_ground
    mov ax, 2                   ; pose 2 = jump
    jmp mar_posedone
mar_ground:
    cmp word [marioxspeed], 0
    je mar_posedone
    test word [tickcount], 4    ; running: change picture every 4 ticks
    jz mar_posedone
    mov ax, 1                   ; pose 1 = run
mar_posedone:
    mov cx, [marioy]
    sub cx, 16                  ; top of a Small Mario
    mov dl, [facing]            ; flags: bit 0 = mirror
    xor dh, dh
    cmp byte [form], 0
    je mar_lookup
    add ax, 3                   ; Super pictures come after the Small ones
    sub cx, 16                  ; Super Mario is 32 rows high
    or dx, 2                    ; flags: bit 1 = 32 rows
mar_lookup:
    shl ax, 1                   ; table of words
    mov si, ax
    mov si, [posetable + si]
    cmp word [invulntimer], 0
    je mar_draw
    or dx, 4                    ; flags: bit 2 = blink
mar_draw:
    push bx                     ; x
    push cx                     ; y
    push si                     ; picture
    push dx                     ; flags
    call DrawSprite
mar_end:
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret

; name:    DrawHUD
; purpose: draw the top strip: score, coins, world, time, lives, health
; inputs:  none
; outputs: none
; changes: none
DrawHUD:
    push ax
    push 0
    push 0
    push SCREEN_W
    push 16
    push C_BLACK
    call FillRect

    push 4
    push 0
    push lblscore
    push C_YELLOW
    call DrawText
    push 64
    push 0
    push lblcoins
    push C_YELLOW
    call DrawText
    push 116
    push 0
    push lblworld
    push C_YELLOW
    call DrawText
    push 168
    push 0
    push lbltime
    push C_YELLOW
    call DrawText
    push 212
    push 0
    push lbllives
    push C_YELLOW
    call DrawText
    push 264
    push 0
    push lblhealth
    push C_YELLOW
    call DrawText

    push 4
    push 8
    call DrawScore

    push 64
    push 8
    push 'x'
    push C_WHITE
    call DrawChar
    push 72
    push 8
    push word [coins]
    push 2
    push C_WHITE
    call DrawNumber

    push 116
    push 8
    push txtworld
    push C_WHITE
    call DrawText

    push 168
    push 8
    push word [clock]
    push 3
    push C_WHITE
    call DrawNumber

    push 212
    push 8
    push 'x'
    push C_WHITE
    call DrawChar
    mov ax, 1                  ; one digit, two if lives are 10 or more
    cmp word [lives], 10
    jb hud_lives
    mov ax, 2
hud_lives:
    push 220
    push 8
    push word [lives]
    push ax
    push C_WHITE
    call DrawNumber

    push 272
    push 9
    push art_heart_full
    call DrawRectList
    mov ax, art_heart_empty    ; second heart is full only with health 2
    cmp word [health], 2
    jne hud_heart2
    mov ax, art_heart_full
hud_heart2:
    push 284
    push 9
    push ax
    call DrawRectList
    pop ax
    ret

; name:    DrawKeyTest
; purpose: three squares at the bottom, white while Right, Shift, Space are held
; inputs:  none
; outputs: none
; changes: none
DrawKeyTest:
    push ax
    push bx
    push dx
    push si
    xor bx, bx
kt_loop:
    mov ax, bx
    shl ax, 4
    add ax, 200
    push ax                    ; x
    push 192                   ; y
    push 12                    ; width
    push 8                     ; height
    mov dl, [testkeys + bx]
    xor dh, dh
    mov si, dx
    mov ax, C_GRAY
    cmp byte [keystate + si], 0
    je kt_draw
    mov ax, C_WHITE
kt_draw:
    push ax                    ; colour
    call FillRect
    inc bx
    cmp bx, 3
    jb kt_loop
    pop si
    pop dx
    pop bx
    pop ax
    ret

; name:    DrawDebug
; purpose: test line at the bottom: Mario x, camera x, Mario screen x, keys
; inputs:  none
; outputs: none
; changes: none
DrawDebug:
    push ax
    push 0
    push 192
    push txtmx
    push C_WHITE
    call DrawText
    push 16
    push 192
    push word [mariox]
    push 4
    push C_WHITE
    call DrawNumber
    push 56
    push 192
    push txtcx
    push C_WHITE
    call DrawText
    push 72
    push 192
    push word [camerax]
    push 4
    push C_WHITE
    call DrawNumber
    push 112
    push 192
    push txtsx
    push C_WHITE
    call DrawText
    mov ax, [mariox]
    sub ax, [camerax]
    push 128
    push 192
    push ax
    push 4
    push C_WHITE
    call DrawNumber
    mov al, [dead]
    xor ah, ah
    push 268
    push 192
    push ax
    push 1
    push C_WHITE
    call DrawNumber
    mov al, [flagtouch]
    xor ah, ah
    push 280
    push 192
    push ax
    push 1
    push C_WHITE
    call DrawNumber
    push 292
    push 192
    push word [flagrow]
    push 2
    push C_WHITE
    call DrawNumber
    call DrawKeyTest
    pop ax
    ret

; name:    DrawSpriteTest
; purpose: draw every sprite from the spritetests table
; inputs:  none
; outputs: none
; changes: none
DrawSpriteTest:
    push ax
    push si
    mov si, spritetests
sprt_loop:
    mov ax, [si]
    cmp ax, 7FFFh
    je sprt_end
    push ax
    push word [si+2]
    push word [si+4]
    push word [si+6]
    call DrawSprite
    add si, 8
    jmp sprt_loop
sprt_end:
    pop si
    pop ax
    ret

; name:    DebugKeys
; purpose: debug keys (write them in the README):
;          T sprite test screen, S Small / Super, C coins = 99, K clock = 5 s
; inputs:  none
; outputs: none
; changes: none
DebugKeys:
    push ax
    mov al, [keystate + KEY_T]
    cmp al, [lastt]
    je dk_s
    mov [lastt], al
    cmp al, 0
    je dk_s
    xor byte [testmode], 1     ; T was just pressed
dk_s:
    mov al, [keystate + KEY_S]
    cmp al, [lasts]
    je dk_c
    mov [lasts], al
    cmp al, 0
    je dk_c
    call ToggleForm            ; S was just pressed
dk_c:
    cmp byte [keystate + KEY_C], 0
    je dk_k
    mov word [coins], 99
dk_k:
    cmp byte [keystate + KEY_K], 0
    je dk_end
    mov word [clock], 5
dk_end:
    pop ax
    ret

; name:    DrawScene
; purpose: clear the frame buffer and draw everything into it
; inputs:  none
; outputs: none
; changes: none
DrawScene:
    push C_SKY
    call ClearBuffer
    cmp byte [testmode], 0
    jne scn_test
    push word [camerax]
    call DrawMap
    call DrawEnemies
    call DrawMario
    call DrawHUD
    call DrawDebug
    ret
scn_test:
    call DrawSpriteTest
    call DrawColorBar
    ret

