; Super Mario Engine - modular NASM source (Modules 1-15)
; Build: nasm mario.asm -f bin -o MARIO.COM

org 100h

jmp main

; Module files follow the project specification (Modules 1-15).
%include "modules/01_foundation.inc"
%include "modules/02_video_graphics.inc"
%include "modules/03_level_map.inc"
%include "modules/04_sprites.inc"
%include "modules/05_frame_buffer.inc"
%include "modules/06_camera.inc"
%include "modules/07_keyboard.inc"
%include "modules/08_timer.inc"
%include "modules/09_player_physics.inc"
%include "modules/10_collision.inc"
%include "modules/11_enemies_shells.inc"
%include "modules/12_blocks_coins_powerups.inc"
%include "modules/13_score_health_hud.inc"
%include "modules/14_game_states.inc"
%include "modules/15_restart_exit_main.inc"
