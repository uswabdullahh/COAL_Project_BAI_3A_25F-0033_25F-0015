; name:    TimerHandler
; purpose: our INT 8, runs 30 times a second. It counts the tick, then
;          calls the original handler 18.2 times a second (chaining) so the
;          DOS clock keeps the right time. The original handler sends the
;          end-of-interrupt itself, in the other ticks we send it.
; inputs:  none
; outputs: tickcount goes up
; changes: none
TimerHandler:
    push ax
    push ds
    mov ax, cs
    mov ds, ax
    inc word [tickcount]
    add word [chainacc], CHAIN_STEP
    cmp word [chainacc], CHAIN_LIMIT
    jb th_eoi
    sub word [chainacc], CHAIN_LIMIT
    pushf
    call far [oldint8off]
    jmp th_end
th_eoi:
    mov al, 20h
    out 20h, al
th_end:
    pop ds
    pop ax
    iret

; name:    InstallHandlers
; purpose: save old INT 8 and INT 9, install ours, set timer to about 30 Hz
; inputs:  none
; outputs: none
; changes: none
InstallHandlers:
    push ax
    push bx
    push dx
    push es

    mov ax, 3508h
    int 21h
    mov [oldint8off], bx
    mov [oldint8seg], es
    mov ax, 3509h
    int 21h
    mov [oldint9off], bx
    mov [oldint9seg], es

    mov byte [handlerson], 1

    mov dx, TimerHandler
    mov ax, 2508h
    int 21h
    mov dx, KeyboardHandler
    mov ax, 2509h
    int 21h

    mov al, 36h
    out 43h, al
    mov ax, 39772
    out 40h, al
    mov al, ah
    out 40h, al

    pop es
    pop dx
    pop bx
    pop ax
    ret

; name:    RestoreHandlers
; purpose: put back the old vectors and the normal timer speed
; inputs:  none
; outputs: none
; changes: none
RestoreHandlers:
    push ax
    push bx
    push cx
    push dx
    push si
    push ds
    cmp byte [handlerson], 0
    je restore_end

    mov al, 36h
    out 43h, al
    xor al, al
    out 40h, al
    out 40h, al

    mov dx, [oldint8off]
    mov bx, [oldint8seg]
    mov cx, [oldint9off]
    mov si, [oldint9seg]

    mov ds, bx
    mov ax, 2508h
    int 21h
    mov dx, cx
    mov ds, si
    mov ax, 2509h
    int 21h

    mov ax, cs
    mov ds, ax
    mov byte [handlerson], 0
restore_end:
    pop ds
    pop si
    pop dx
    pop cx
    pop bx
    pop ax
    ret

; name:    UpdateClock
; purpose: count ticks and take one from the clock every TICKS_PER_SEC ticks
; inputs:  stack: number of ticks since the last frame
; outputs: clock and secticks change
; changes: none
UpdateClock:
    push bp
    mov bp, sp
    push ax
    mov ax, [secticks]
    add ax, [bp+4]
clk_loop:
    cmp ax, TICKS_PER_SEC
    jb clk_done
    sub ax, TICKS_PER_SEC
    cmp word [clock], 0
    je clk_loop
    dec word [clock]
    jmp clk_loop
clk_done:
    mov [secticks], ax
    pop ax
    pop bp
    ret 2

