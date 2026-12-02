// LBYARCH MCO2 - x86-to-C interface programming project
// Members: Lanz Bulabos, Walt Hutchison

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#define ASM_ABI
#else
#include <time.h>
#define ASM_ABI __attribute__((ms_abi))   // only used when testing on Linux
#endif

#define RUNS 30

// Implemented in imgCvt.asm
extern void ASM_ABI imgCvtGrayDoubleToInt(int height, int width, double* input, unsigned char* output);

// ---------- Timer (returns time in milliseconds) ----------
static double now_ms(void) {
#ifdef _WIN32
    static LARGE_INTEGER freq;
    LARGE_INTEGER t;
    if (freq.QuadPart == 0) QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&t);
    return (double)t.QuadPart * 1000.0 / (double)freq.QuadPart;
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000.0 + ts.tv_nsec / 1e6;
#endif
}

// ---------- Helpers ----------
static void printImage(int height, int width, unsigned char* img) {
    for (int r = 0; r < height; r++) {
        for (int c = 0; c < width; c++) {
            printf("%d", img[r * width + c]);
            if (c < width - 1) printf(", ");
        }
        printf("\n");
    }
}

// C version of the conversion, used only to check the asm output.
// rint() rounds to the nearest integer (ties go to even), same as the asm.
static void cReference(int height, int width, double* input, unsigned char* output) {
    int total = height * width;
    for (int i = 0; i < total; i++) {
        output[i] = (unsigned char)rint(input[i] * 255.0);
    }
}

// Returns the number of pixels where the asm output and the C output differ
static int countMismatches(int total, unsigned char* asmOut, unsigned char* cOut) {
    int wrong = 0;
    for (int i = 0; i < total; i++) {
        if (asmOut[i] != cOut[i]) wrong++;
    }
    return wrong;
}

// ---------- Part 1: user input ----------
static void runUserInput(void) {
    int height, width;

    printf("=== Part 1: Convert your own image ===\n");
    printf("Enter height and width: ");
    if (scanf("%d %d", &height, &width) != 2 || height <= 0 || width <= 0) {
        printf("Invalid size.\n");
        return;
    }

    int total = height * width;
    double* input = (double*)malloc(total * sizeof(double));
    unsigned char* output = (unsigned char*)malloc(total * sizeof(unsigned char));
    if (input == NULL || output == NULL) {
        printf("Memory allocation failed.\n");
        free(input);
        free(output);
        return;
    }

    printf("Enter %d pixel values (0.0 to 1.0):\n", total);
    for (int i = 0; i < total; i++) {
        if (scanf("%lf", &input[i]) != 1) {
            printf("Invalid pixel value.\n");
            free(input);
            free(output);
            return;
        }
    }

    imgCvtGrayDoubleToInt(height, width, input, output);

    printf("\nOutput (integer pixel values):\n");
    printImage(height, width, output);

    free(input);
    free(output);
}

// ---------- Part 2: timing + correctness check ----------
static void runBenchmark(int height, int width) {
    int total = height * width;
    double* input = (double*)malloc(total * sizeof(double));
    unsigned char* asmOut = (unsigned char*)malloc(total * sizeof(unsigned char));
    unsigned char* cOut = (unsigned char*)malloc(total * sizeof(unsigned char));
    if (input == NULL || asmOut == NULL || cOut == NULL) {
        printf("%4d x %-4d : memory allocation failed\n", width, height);
        free(input);
        free(asmOut);
        free(cOut);
        return;
    }

    // Fill with random pixel values from 0.0 to 1.0
    for (int i = 0; i < total; i++) {
        input[i] = (double)rand() / (double)RAND_MAX;
    }

    // Time the asm function over RUNS runs
    double totalTime = 0.0;
    for (int run = 0; run < RUNS; run++) {
        double start = now_ms();
        imgCvtGrayDoubleToInt(height, width, input, asmOut);
        double end = now_ms();
        totalTime += end - start;
    }
    double avgTime = totalTime / RUNS;

    // Correctness check against the C version
    cReference(height, width, input, cOut);
    int wrong = countMismatches(total, asmOut, cOut);

    printf("%4d x %-4d | avg time: %10.6f ms | correctness: %s",
           width, height, avgTime, wrong == 0 ? "CORRECT" : "WRONG");
    if (wrong > 0) printf(" (%d mismatches)", wrong);
    printf("\n");

    // Show the first few pixels so the check can be seen in the screenshot
    int show = total < 5 ? total : 5;
    printf("            first %d pixels: ", show);
    for (int i = 0; i < show; i++) {
        printf("%.4f->%d(asm)/%d(C)  ", input[i], asmOut[i], cOut[i]);
    }
    printf("\n\n");

    free(input);
    free(asmOut);
    free(cOut);
}

int main(void) {
    srand((unsigned int)time(NULL));

    runUserInput();

    printf("\n=== Part 2: Timing (%d runs each) and correctness check ===\n", RUNS);
    runBenchmark(10, 10);
    runBenchmark(100, 100);
    runBenchmark(1000, 1000);

    return 0;
}