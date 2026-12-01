# LBYARCH MCO2: Grayscale Image Conversion (C and x86-64)

Converts a grayscale image from double float pixel values (0 to 1) to 8-bit unsigned integer pixel values (0 to 255).
C handles input, memory, and output. The conversion is done in x86-64 assembly using scalar SIMD registers and instructions.

## Group Members
- Bulabos, Lanz Jenvic F.
- Hutchison, Walt Derek A.

## How to Build and Run
Requirements: NASM and GCC (64-bit)

```
build.bat
```

## Execution Time and Performance Analysis
Average execution time of the assembly function over 30 runs:

| Image Size (width x height) | Average Time (ms) |
|---|---|
| 10 x 10 | |
| 100 x 100 | |
| 1000 x 1000 | |

**Analysis:**
[Write a short analysis here]

## Program Output with Correctness Check
![Program output](screenshots/output.png)

## Video Demo (5 to 10 mins)
[Link to video here]

Shows the source code, compilation, and execution of the C and x86-64 program.
