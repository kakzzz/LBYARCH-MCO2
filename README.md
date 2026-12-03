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
| 10 x 10 | 0.000130 ms |
| 100 x 100 | 0.005093 ms |
| 1000 x 1000 | 0.736640 ms |

**Analysis:**
The benchmark results show that execution time increases as the input image size increase. The 10×10 image has the shortest execution time because it only processes 100 pixels, while the 100×100 and 1000×1000 images require processing 10,000 and 1,000,000 pixels, respectively.

The assembly implementation processes each pixel using scalar SIMD instructions. Each pixel gets multiplied by 255.0, converted from double-precision floating point to an integer, and stored as an 8-bit unsigned integer. Since every pixel must go through this process, larger images take more loop iterations and memory accesses, resulting in longer execution times.

The average execution time of the assembly function was calculated from 30 runs for each input image size. The same randomly generated input values were reused across the 30 runs for each image size, ensuring that the benchmark measured the conversion function under consistent input conditions.

## Program Output with Correctness Check
![Program output](screenshots/output.png)

## Video Demo (5 to 10 mins)
[Link to video here]

Shows the source code, compilation, and execution of the C and x86-64 program.
