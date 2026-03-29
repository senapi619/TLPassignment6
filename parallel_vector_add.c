#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <omp.h>

#define SIZE 10000000

int main() {
    float *a, *b, *c;
    int i;
    double start, end;

    // Allocate memory
    a = (float*)malloc(SIZE * sizeof(float));
    b = (float*)malloc(SIZE * sizeof(float));
    c = (float*)malloc(SIZE * sizeof(float));

    if (a == NULL || b == NULL || c == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    // Initialize arrays
    #pragma omp parallel for
    for (i = 0; i < SIZE; i++) {
        a[i] = i * 1.0f;
        b[i] = i * 2.0f;
    }

    // Parallel vector addition
    printf("Performing parallel vector addition...\n");
    start = omp_get_wtime();

    #pragma omp parallel for
    for (i = 0; i < SIZE; i++) {
        c[i] = a[i] + b[i];
    }

    end = omp_get_wtime();

    printf("Parallel time: %f seconds\n", end - start);
    printf("Using %d threads\n", omp_get_max_threads());

    // Verify a few results
    printf("First 5 results: ");
    for (i = 0; i < 5; i++) {
        printf("%f ", c[i]);
    }
    printf("\n");

    free(a);
    free(b);
    free(c);

    return 0;
}
