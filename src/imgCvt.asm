; LBYARCH MCO2 - imgCvtGrayDoubleToInt
; Members: [Member 1], [Member 2]
; Must use scalar SIMD registers (xmm) and scalar SIMD floating-point instructions

section .data
    ; constants go here

section .text
bits 64
default rel

global imgCvtGrayDoubleToInt

; void imgCvtGrayDoubleToInt(int height, int width, double* input, unsigned char* output)
; Windows x64 calling convention: rcx = height, rdx = width, r8 = input, r9 = output
imgCvtGrayDoubleToInt:
    ; TODO: implement
    ret
