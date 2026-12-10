; name:    UpdateCamera
; purpose: camera rule of section 5.3 (follow Mario past screen x 160,
;          never go back, stop at the end of the level, left wall)
; inputs:  none (uses mariox, camerax)
; outputs: camerax, and mariox / marioxspeed at the left wall
; changes: none
UpdateCamera:
    push ax
    push bx
    mov ax, [mariox]
    mov bx, ax
    sub bx, [camerax]          ; screen x
    cmp bx, CAM_MIDDLE
    jle cam_wall
    sub ax, CAM_MIDDLE         ; new camera
    cmp ax, MAX_CAMERA
    jle cam_max
    mov ax, MAX_CAMERA
cam_max:
    cmp ax, [camerax]
    jle cam_wall               ; the camera never moves back
    mov [camerax], ax
cam_wall:
    mov ax, [mariox]
    cmp ax, [camerax]
    jge cam_end
    mov ax, [camerax]
    mov [mariox], ax           ; stop at the left edge of the screen
    mov word [marioxspeed], 0
cam_end:
    pop bx
    pop ax
    ret

