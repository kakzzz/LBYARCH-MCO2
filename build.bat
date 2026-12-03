@echo off
nasm -f win64 src\imgCvt.asm -o imgCvt.obj
gcc -c src\main.c -o main.obj -m64
gcc main.obj imgCvt.obj -o main.exe -m64
main.exe
pause