; LBYARCH MCO2 - imgCvtGrayDoubleToInt
; Members: Lanz Bulabos, Walt Hutchison

section .data
    scale dq 255.0

section .text
bits 64
default rel

global imgCvtGrayDoubleToInt

; void imgCvtGrayDoubleToInt(int height, int width, double* input, unsigned char* output)
; Windows x64 calling convention: rcx = height, rdx = width, r8 = input, r9 = output

imgCvtGrayDoubleToInt:
    ; Calculate total number of pixels
    mov eax, ecx
    imul eax, edx

    ; Load conversion multiplier
    movsd xmm1, [scale]

    ; Initialize pixel counter
    xor r10d, r10d

convert_loop:
    ; Check if all pixels are done
    cmp r10d, eax
    jge end_loop

    ; Load one double-precision pixel
    movsd xmm0, [r8 + r10*8]

    ; Multiply pixel value by 255.0
    mulsd xmm0, xmm1

    ; Round to nearest integer
    roundsd xmm0, xmm0, 0

    ; Convert rounded double to 32-bit integer
    cvtsd2si r11d, xmm0

    ; Store in output
    mov [r9 + r10], r11b

    ; Go to the next pixel
    inc r10d
    jmp convert_loop

end_loop:
    ret
