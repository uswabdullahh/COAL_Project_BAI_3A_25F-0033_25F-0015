; name:    KeyboardHandler
; purpose: our INT 9, keystate is 1 while a key is down and 0 when released
; inputs:  none
; outputs: keystate table
; changes: none
KeyboardHandler:
    push ax
    push bx
    push ds
    mov ax, cs
    mov ds, ax
    in al, 60h
    cmp al, 0E0h
    je key_end
    mov bl, al
    and bl, 7Fh
    xor bh, bh
    test al, 80h
    jnz key_release
    mov byte [keystate + bx], 1
    jmp key_end
key_release:
    mov byte [keystate + bx], 0
key_end:
    mov al, 20h
    out 20h, al
    pop ds
    pop bx
    pop ax
    iret

