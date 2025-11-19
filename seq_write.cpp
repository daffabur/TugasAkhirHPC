#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FILE_SIZE_MB 500   // 500 MB
#define BLOCK_SIZE 1048576 // 1 MB

int main() {
    FILE *fp = fopen("testfile.bin", "wb");
    if (!fp) {
        perror("File open failed");
        return 1;
    }

    char *buffer = malloc(BLOCK_SIZE);
    if (!buffer) {
        perror("Memory allocation failed");
        return 1;
    }

    // Fill buffer with some data
    for (int i = 0; i < BLOCK_SIZE; i++) buffer[i] = 'A';

    clock_t start = clock();

    for (int i = 0; i < FILE_SIZE_MB; i++) {
        fwrite(buffer, BLOCK_SIZE, 1, fp);
    }

    clock_t end = clock();
    fclose(fp);
    free(buffer);

    double seconds = (double)(end - start) / CLOCKS_PER_SEC;
    double throughput = (double)FILE_SIZE_MB / seconds;

    printf("Sequential Write Speed: %.2f MB/s\n", throughput);

    return 0;
}