ClearBuffer:
    push bp
    mov bp, sp
    push ax
    push cx
    push di
    push es
    mov es, [frameseg]
    xor di, di
    mov ax, [bp+4]
    mov ah, al
    mov cx, 32000
    cld
    rep stosw
    pop es
    pop di
    pop cx
    pop ax
    pop bp
    ret 2

; name:    CopyBufferToScreen
; purpose: copy the frame buffer to video memory
; inputs:  none
; outputs: none
; changes: none
CopyBufferToScreen:
    push ax
    push cx
    push si
    push di
    push ds
    push es
    mov ax, 0A000h
    mov es, ax
    mov ds, [frameseg]
    xor si, si
    xor di, di
    mov cx, 32000
    cld
    rep movsw
    pop es
    pop ds
    pop di
    pop si
    pop cx
    pop ax
    ret

; name:    SetupMemory
; purpose: free extra memory, then get 64000 bytes for the frame buffer
; inputs:  none
; outputs: carry flag = 1 if it failed, frameseg is filled if it worked
; changes: none (except the carry flag)
SetupMemory:
    push ax
    push bx
    push es
    mov ax, cs
    mov es, ax
    mov bx, 1000h
    mov ah, 4Ah
    int 21h
    jc setupmemory_end
    mov bx, 0FA0h
    mov ah, 48h
    int 21h
    jc setupmemory_end
    mov [frameseg], ax
    clc
setupmemory_end:
    pop es
    pop bx
    pop ax
    ret

; name:    FreeMemory
; purpose: give the frame buffer memory back to DOS
; inputs:  none
; outputs: none
; changes: none
FreeMemory:
    push ax
    push es
    cmp word [frameseg], 0
    je freememory_end
    mov ax, [frameseg]
    mov es, ax
    mov ah, 49h
    int 21h
    mov word [frameseg], 0
freememory_end:
    pop es
    pop ax
    ret

