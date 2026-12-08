@echo off
nasm mario.asm -f bin -o MARIO.COM
if errorlevel 1 pause
