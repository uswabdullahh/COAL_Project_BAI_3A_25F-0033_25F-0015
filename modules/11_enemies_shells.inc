BounceMario:
    push bp
    mov bp, sp
    push ax
    mov ax, [bp+4]
    mov [marioy], ax
    mov byte [marioyfrac], 0
    mov word [marioyspeed], STOMP_BOUNCE
    mov byte [onground], 0
    pop ax
    pop bp
    ret 2

; name:    ResetEnemies
; purpose: copy the start table over the enemy table with one block move
; inputs:  none
; outputs: enemies
; changes: none
ResetEnemies:
    push ax
    push cx
    push si
    push di
    push es
    mov ax, ds
    mov es, ax
    mov si, enemyinit
    mov di, enemies
    mov cx, ENEMY_SIZE * ENEMY_SLOTS / 2
    cld
    rep movsw
    pop es
    pop di
    pop si
    pop cx
    pop ax
    ret

; name:    EnemyMove
; purpose: move an enemy sideways by its speed in its direction
;          (fraction first, the carry goes to the whole part)
; inputs:  stack: offset of the enemy record
; outputs: E_X, E_XFRAC
; changes: none
EnemyMove:
    push bp
    mov bp, sp
    push ax
    push bx
    mov bx, [bp+4]
    mov ax, [enemies + bx + E_SPEED]
    cmp byte [enemies + bx + E_DIR], 0
    je em_go
    neg ax                      ; moving left
em_go:
    add [enemies + bx + E_XFRAC], al
    mov al, ah
    cbw
    adc ax, 0
    add [enemies + bx + E_X], ax
    pop bx
    pop ax
    pop bp
    ret 2

; name:    EnemyFall
; purpose: gravity for an enemy. It stands on solid tiles (tile under the
;          middle of the enemy) and falls where there are none.
; inputs:  stack: offset of the enemy record
; outputs: E_Y, E_YFRAC, E_YSPEED
; changes: none
EnemyFall:
    push bp
    mov bp, sp
    push ax
    push bx
    push cx
    push dx
    mov bx, [bp+4]
    mov ax, [enemies + bx + E_YSPEED]
    add ax, GRAVITY
    cmp ax, MAX_FALL
    jle efl_store
    mov ax, MAX_FALL
efl_store:
    mov [enemies + bx + E_YSPEED], ax
    add [enemies + bx + E_YFRAC], al
    mov al, ah
    cbw
    adc ax, 0
    add [enemies + bx + E_Y], ax
    mov cx, [enemies + bx + E_X]
    add cx, 8                   ; middle of the enemy
    mov dx, [enemies + bx + E_Y]
    add dx, 15                  ; bottom pixel row
    push cx
    push dx
    push MODE_SOLID
    call TestPoint
    cmp ax, 0
    je efl_probe
    shr dx, 4
    shl dx, 4
    sub dx, 16                  ; stand on top of that tile
    mov [enemies + bx + E_Y], dx
    mov byte [enemies + bx + E_YFRAC], 0
    mov word [enemies + bx + E_YSPEED], 0
efl_probe:
    mov dx, [enemies + bx + E_Y]
    add dx, 16                  ; the row under the feet
    push cx
    push dx
    push MODE_SOLID
    call TestPoint
    cmp ax, 0
    je efl_end
    mov word [enemies + bx + E_YSPEED], 0
    mov byte [enemies + bx + E_YFRAC], 0
efl_end:
    pop dx
    pop cx
    pop bx
    pop ax
    pop bp
    ret 2

; name:    EnemiesOverlap
; purpose: do two enemy records overlap (both are 16 x 16)?
; inputs:  stack: offset of enemy A, offset of enemy B
; outputs: AX = 1 or 0
; changes: AX
EnemiesOverlap:
    push bp
    mov bp, sp
    push bx
    mov bx, [bp+6]
    push word [enemies + bx + E_X]
    push word [enemies + bx + E_Y]
    push 16
    push 16
    mov bx, [bp+4]
    push word [enemies + bx + E_X]
    push word [enemies + bx + E_Y]
    push 16
    push 16
    call RectOverlap
    pop bx
    pop bp
    ret 4

; name:    EnemyHitsOther
; purpose: does this enemy overlap another walking enemy or a standing shell?
; inputs:  stack: offset of the enemy record
; outputs: AX = 1 or 0
; changes: AX
EnemyHitsOther:
    push bp
    mov bp, sp
    push bx
    push di
    mov bx, [bp+4]
    xor di, di
eho_loop:
    cmp di, bx
    je eho_next                 ; not itself
    cmp byte [enemies + di + E_TYPE], 0
    je eho_next
    cmp byte [enemies + di + E_TYPE], ET_MUSHROOM
    je eho_next
    mov al, [enemies + di + E_STATE]
    cmp al, ES_WALK
    je eho_check
    cmp al, ES_SHELL
    jne eho_next
eho_check:
    push bx
    push di
    call EnemiesOverlap
    cmp ax, 0
    jne eho_end
eho_next:
    add di, ENEMY_SIZE
    cmp di, ENEMY_SIZE * ENEMY_SLOTS
    jb eho_loop
    xor ax, ax
eho_end:
    pop di
    pop bx
    pop bp
    ret 2

; name:    EnemyBlocked
; purpose: has the enemy just walked into a wall or another enemy? A Koopa
;          also stops at the edge of a platform (no ground in front).
; inputs:  stack: offset of the enemy record
; outputs: AX = 1 if it must turn round
; changes: AX
EnemyBlocked:
    push bp
    mov bp, sp
    push bx
    push cx
    push dx
    mov bx, [bp+4]
    mov cx, [enemies + bx + E_X]
    cmp byte [enemies + bx + E_DIR], 0
    jne eb_front
    add cx, 15                  ; moving right: look at the right edge
eb_front:
    mov dx, [enemies + bx + E_Y]
    add dx, 8                   ; half way up the enemy
    push cx
    push dx
    push MODE_SOLID
    call TestPoint
    cmp ax, 0
    jne eb_end                  ; wall
    cmp byte [enemies + bx + E_TYPE], ET_KOOPA
    jne eb_others
    cmp word [enemies + bx + E_YSPEED], 0
    jne eb_others               ; falling: no edge test
    mov dx, [enemies + bx + E_Y]
    add dx, 16                  ; the row under the front foot
    push cx
    push dx
    push MODE_SOLID
    call TestPoint
    cmp ax, 0
    jne eb_others               ; there is ground
    mov ax, 1                   ; platform edge
    jmp eb_end
eb_others:
    push bx
    call EnemyHitsOther
eb_end:
    pop dx
    pop cx
    pop bx
    pop bp
    ret 2

; name:    EnemyWait
; purpose: an enemy stands still until it is within one tile of the screen
; inputs:  stack: offset of the enemy record
; outputs: E_STATE
; changes: none
EnemyWait:
    push bp
    mov bp, sp
    push ax
    push bx
    mov bx, [bp+4]
    mov ax, [camerax]
    add ax, 336                 ; screen width + one tile
    cmp [enemies + bx + E_X], ax
    jge ewt_end
    mov byte [enemies + bx + E_STATE], ES_WALK
ewt_end:
    pop bx
    pop ax
    pop bp
    ret 2

; name:    EnemyWalk
; purpose: a walking Goomba or Koopa: move, turn round if blocked, fall
; inputs:  stack: offset of the enemy record
; outputs: enemy record
; changes: none
EnemyWalk:
    push bp
    mov bp, sp
    push ax
    push bx
    mov bx, [bp+4]
    mov ax, [enemies + bx + E_X]
    mov [eoldx], ax
    mov al, [enemies + bx + E_XFRAC]
    mov [eoldfrac], al
    push bx
    call EnemyMove
    push bx
    call EnemyBlocked
    cmp ax, 0
    je ewk_ok
    mov ax, [eoldx]             ; go back and turn round
    mov [enemies + bx + E_X], ax
    mov al, [eoldfrac]
    mov [enemies + bx + E_XFRAC], al
    xor byte [enemies + bx + E_DIR], 1
ewk_ok:
    push bx
    call EnemyFall
    pop bx
    pop ax
    pop bp
    ret 2

; name:    EnemyFlat
; purpose: a stomped Goomba stays flat for about 1 second, then it is removed
; inputs:  stack: offset of the enemy record
; outputs: enemy record
; changes: none
EnemyFlat:
    push bp
    mov bp, sp
    push bx
    mov bx, [bp+4]
    dec word [enemies + bx + E_TIMER]
    jnz efa_end
    mov byte [enemies + bx + E_TYPE], 0
efa_end:
    pop bx
    pop bp
    ret 2

; name:    EnemyShell
; purpose: a standing shell: count the kick grace time, fall if there is no ground
; inputs:  stack: offset of the enemy record
; outputs: enemy record
; changes: none
EnemyShell:
    push bp
    mov bp, sp
    push bx
    mov bx, [bp+4]
    cmp word [enemies + bx + E_TIMER], 0
    je esh_fall
    dec word [enemies + bx + E_TIMER]
esh_fall:
    push bx
    call EnemyFall
    pop bx
    pop bp
    ret 2

; name:    EnemyKills
; purpose: a sliding shell removes every walking enemy it touches (+500 each)
; inputs:  stack: offset of the sliding shell
; outputs: enemy table, score
; changes: none
EnemyKills:
    push bp
    mov bp, sp
    push ax
    push bx
    push di
    mov bx, [bp+4]
    xor di, di
ek_loop:
    cmp di, bx
    je ek_next                  ; not itself
    cmp byte [enemies + di + E_TYPE], 0
    je ek_next
    cmp byte [enemies + di + E_TYPE], ET_MUSHROOM
    je ek_next
    cmp byte [enemies + di + E_STATE], ES_WALK
    jne ek_next
    push bx
    push di
    call EnemiesOverlap
    cmp ax, 0
    je ek_next
    mov byte [enemies + di + E_TYPE], 0
    push 500
    call AddScore
ek_next:
    add di, ENEMY_SIZE
    cmp di, ENEMY_SIZE * ENEMY_SLOTS
    jb ek_loop
    pop di
    pop bx
    pop ax
    pop bp
    ret 2

; name:    EnemySlide
; purpose: a sliding shell: fast, bounces off walls, kills enemies it touches
; inputs:  stack: offset of the enemy record
; outputs: enemy record
; changes: none
EnemySlide:
    push bp
    mov bp, sp
    push ax
    push bx
    push cx
    push dx
    mov bx, [bp+4]
    cmp word [enemies + bx + E_TIMER], 0
    je esl_move
    dec word [enemies + bx + E_TIMER]
esl_move:
    mov ax, [enemies + bx + E_X]
    mov [eoldx], ax
    mov al, [enemies + bx + E_XFRAC]
    mov [eoldfrac], al
    push bx
    call EnemyMove
    mov cx, [enemies + bx + E_X]
    cmp byte [enemies + bx + E_DIR], 0
    jne esl_front
    add cx, 15
esl_front:
    mov dx, [enemies + bx + E_Y]
    add dx, 8
    push cx
    push dx
    push MODE_SOLID
    call TestPoint
    cmp ax, 0
    je esl_kill
    mov ax, [eoldx]             ; wall: go back and bounce
    mov [enemies + bx + E_X], ax
    mov al, [eoldfrac]
    mov [enemies + bx + E_XFRAC], al
    xor byte [enemies + bx + E_DIR], 1
esl_kill:
    push bx
    call EnemyKills
    push bx
    call EnemyFall
    pop dx
    pop cx
    pop bx
    pop ax
    pop bp
    ret 2

; name:    UpdateOneEnemy
; purpose: remove the enemy if it is far left of the camera or below the map,
;          otherwise run the code of its state
; inputs:  stack: offset of the enemy record
; outputs: enemy record
; changes: none
UpdateOneEnemy:
    push bp
    mov bp, sp
    push ax
    push bx
    mov bx, [bp+4]
    mov ax, [camerax]
    sub ax, 32
    cmp [enemies + bx + E_X], ax
    jl uo_remove                ; more than 32 pixels left of the screen
    cmp word [enemies + bx + E_Y], MAP_PX_H
    jl uo_alive
uo_remove:
    mov byte [enemies + bx + E_TYPE], 0
    jmp uo_end
uo_alive:
    cmp byte [enemies + bx + E_TYPE], ET_MUSHROOM
    jne uo_notm
    push bx
    call EnemyMushroom
    jmp uo_end
uo_notm:
    mov al, [enemies + bx + E_STATE]
    cmp al, ES_WAIT
    jne uo_n1
    push bx
    call EnemyWait
    jmp uo_end
uo_n1:
    cmp al, ES_WALK
    jne uo_n2
    push bx
    call EnemyWalk
    jmp uo_end
uo_n2:
    cmp al, ES_FLAT
    jne uo_n3
    push bx
    call EnemyFlat
    jmp uo_end
uo_n3:
    cmp al, ES_SHELL
    jne uo_n4
    push bx
    call EnemyShell
    jmp uo_end
uo_n4:
    push bx
    call EnemySlide
uo_end:
    pop bx
    pop ax
    pop bp
    ret 2

; name:    UpdateEnemies
; purpose: walk through the enemy table and update every used record
; inputs:  none
; outputs: enemy table
; changes: none
UpdateEnemies:
    push si
    xor si, si
ue_loop:
    cmp byte [enemies + si + E_TYPE], 0
    je ue_next
    push si
    call UpdateOneEnemy
ue_next:
    add si, ENEMY_SIZE
    cmp si, ENEMY_SIZE * ENEMY_SLOTS
    jb ue_loop
    pop si
    ret

; name:    MarioOverlaps
; purpose: does Mario's hitbox (12 wide, 16 or 32 high) overlap an enemy?
; inputs:  stack: offset of the enemy record
; outputs: AX = 1 or 0
; changes: AX
MarioOverlaps:
    push bp
    mov bp, sp
    push bx
    push cx
    mov bx, [bp+4]
    call MarioHeight            ; AX = height
    mov cx, [mariox]
    add cx, 2
    push cx                     ; x1
    mov cx, [marioy]
    sub cx, ax
    push cx                     ; y1 = top of Mario
    push 12                     ; width1
    push ax                     ; height1
    push word [enemies + bx + E_X]
    push word [enemies + bx + E_Y]
    push 16
    push 16
    call RectOverlap
    pop cx
    pop bx
    pop bp
    ret 2

; name:    StompEnemy
; purpose: Mario stomped a walking enemy. A Goomba becomes flat, a Koopa
;          becomes a standing shell. Stomp chain points, Mario bounces.
; inputs:  stack: offset of the enemy record
; outputs: enemy record, score, Mario
; changes: none
StompEnemy:
    push bp
    mov bp, sp
    push bx
    mov bx, [bp+4]
    cmp byte [enemies + bx + E_TYPE], ET_GOOMBA
    jne se_koopa
    mov byte [enemies + bx + E_STATE], ES_FLAT
    mov word [enemies + bx + E_TIMER], FLAT_TIME
    jmp se_common
se_koopa:
    mov byte [enemies + bx + E_STATE], ES_SHELL
    mov word [enemies + bx + E_SPEED], 0
    mov word [enemies + bx + E_TIMER], KICK_GRACE
se_common:
    call StompScore
    push word [enemies + bx + E_Y]
    call BounceMario
    pop bx
    pop bp
    ret 2

; name:    KickShell
; purpose: Mario kicks a standing shell: +400, it slides away from Mario
;          and ignores him for 8 frames. A kick by stomping also bounces him.
; inputs:  stack: offset of the enemy record
; outputs: enemy record, score
; changes: none
KickShell:
    push bp
    mov bp, sp
    push ax
    push bx
    mov bx, [bp+4]
    push 400
    call AddScore
    mov byte [enemies + bx + E_STATE], ES_SLIDE
    mov word [enemies + bx + E_SPEED], SHELL_SPEED
    mov word [enemies + bx + E_TIMER], KICK_GRACE
    mov byte [enemies + bx + E_DIR], 1      ; away from Mario: left
    mov ax, [mariox]
    cmp ax, [enemies + bx + E_X]
    jge ks_bounce
    mov byte [enemies + bx + E_DIR], 0      ; Mario is on the left: right
ks_bounce:
    cmp word [marioyspeed], 0
    jle ks_end                  ; only if Mario was coming down
    push word [enemies + bx + E_Y]
    call BounceMario
ks_end:
    pop bx
    pop ax
    pop bp
    ret 2

; name:    ResolveContact
; purpose: Mario touches an enemy (Section 5.6)
;          walking enemy: stomp or hurt.  standing shell: kick.
;          sliding shell: stomp stops it, otherwise Mario is hurt.
;          A shell in its kick grace time ignores Mario.
; inputs:  stack: offset of the enemy record
; outputs: enemy record, score, Mario
; changes: none
ResolveContact:
    push bp
    mov bp, sp
    push ax
    push bx
    mov bx, [bp+4]
    cmp byte [enemies + bx + E_STATE], ES_WALK
    jne rc_shell
    push word [enemies + bx + E_Y]
    push 16
    call StompOrHurt
    cmp ax, 0
    je rc_hurt
    push bx
    call StompEnemy
    jmp rc_end
rc_hurt:
    call HurtMario
    jmp rc_end
rc_shell:
    cmp word [enemies + bx + E_TIMER], 0
    jne rc_end                  ; grace time
    cmp byte [enemies + bx + E_STATE], ES_SLIDE
    je rc_slide
    push bx
    call KickShell
    jmp rc_end
rc_slide:
    push word [enemies + bx + E_Y]
    push 16
    call StompOrHurt
    cmp ax, 0
    je rc_hurt
    mov byte [enemies + bx + E_STATE], ES_SHELL
    mov word [enemies + bx + E_SPEED], 0
    mov word [enemies + bx + E_TIMER], KICK_GRACE
    call StompScore
    push word [enemies + bx + E_Y]
    call BounceMario
rc_end:
    pop bx
    pop ax
    pop bp
    ret 2

; name:    EnemiesVsMario
; purpose: frame step 5: test Mario against every active enemy
; inputs:  none
; outputs: enemy table, Mario, score
; changes: none
EnemiesVsMario:
    push ax
    push si
    cmp byte [dead], 0
    je _sk10
    jmp evm_end
_sk10:
    xor si, si
evm_loop:
    cmp byte [enemies + si + E_TYPE], 0
    jne _sk11
    jmp evm_next
_sk11:
    cmp byte [enemies + si + E_TYPE], ET_MUSHROOM
    jne evm_enemy
    push si                     ; a mushroom: Mario collects it
    call MarioOverlaps
    cmp ax, 0
    je evm_next
    push si
    call CollectMushroom
    jmp evm_next
evm_enemy:
    mov al, [enemies + si + E_STATE]
    cmp al, ES_WALK
    je evm_check
    cmp al, ES_SHELL
    je evm_check
    cmp al, ES_SLIDE
    jne evm_next
evm_check:
    push si
    call MarioOverlaps
    cmp ax, 0
    je evm_next
    push si
    call ResolveContact
evm_next:
    add si, ENEMY_SIZE
    cmp si, ENEMY_SIZE * ENEMY_SLOTS
    jae evm_end
    jmp evm_loop
evm_end:
    pop si
    pop ax
    ret

; name:    DrawEnemies
; purpose: draw every enemy that is on the screen (-16 < screen x < 320)
; inputs:  none
; outputs: none
; changes: none
DrawEnemies:
    push ax
    push bx
    push dx
    push si
    xor si, si
de_loop:
    cmp byte [enemies + si + E_TYPE], 0
    jne _sk12
    jmp de_next
_sk12:
    mov bx, [enemies + si + E_X]
    sub bx, [camerax]           ; screen x
    cmp bx, -16
    jg _sk13
    jmp de_next
_sk13:
    cmp bx, SCREEN_W
    jl _sk14
    jmp de_next
_sk14:
    xor dx, dx                  ; flags: 1 = mirror
    cmp byte [enemies + si + E_TYPE], ET_MUSHROOM
    jne de_notm
    mov ax, spr_mushroom
    jmp de_draw
de_notm:
    cmp byte [enemies + si + E_TYPE], ET_KOOPA
    je de_koopa
    mov ax, spr_goomba_flat
    cmp byte [enemies + si + E_STATE], ES_FLAT
    je de_draw
    mov ax, spr_goomba
    test word [tickcount], 8    ; walking: mirror every 8 ticks
    jz de_draw
    mov dx, 1
    jmp de_draw
de_koopa:
    mov ax, spr_koopa
    cmp byte [enemies + si + E_STATE], ES_WALK
    je de_kdir
    mov ax, spr_shell
de_kdir:
    cmp byte [enemies + si + E_DIR], 0
    jne de_draw
    mov dx, 1                   ; the pictures face left
de_draw:
    push bx
    push word [enemies + si + E_Y]
    push ax
    push dx
    call DrawSprite
de_next:
    add si, ENEMY_SIZE
    cmp si, ENEMY_SIZE * ENEMY_SLOTS
    jae de_end
    jmp de_loop
de_end:
    pop si
    pop dx
    pop bx
    pop ax
    ret

; name:    AddCoin
; purpose: one coin: +200 points, coins + 1. At 100 coins the counter goes
;          back to 0 and Mario gets a life (no points for that).
; inputs:  none
; outputs: score, coins, lives
; changes: none
