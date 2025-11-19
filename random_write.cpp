#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BLOCK_SIZE 4096
#define NUM_OPERATIONS 200000

int main() {
    FILE *fp = fopen("testfile.bin", "r+b");
    if (!fp) {
        perror("Cannot open file");
        return 1;
    }

    char buffer[BLOCK_SIZE];
    for (int i = 0; i < BLOCK_SIZE; i++) buffer[i] = 'X';

    long file_size;
    fseek(fp, 0, SEEK_END);
    file_size = ftell(fp);
    long max_offset = file_size - BLOCK_SIZE;

    srand(time(NULL));

    clock_t start = clock();

    for (int i = 0; i < NUM_OPERATIONS; i++) {
        long offset = (rand() % max_offset);
        fseek(fp, offset, SEEK_SET);
        fwrite(buffer, BLOCK_SIZE, 1, fp);
    }

    clock_t end = clock();

    double duration = (double)(end - start) / CLOCKS_PER_SEC;
    double throughput = ((double)NUM_OPERATIONS * BLOCK_SIZE) / (1024 * 1024) / duration;

    printf("Random Write Throughput: %.2f MB/s\n", throughput);

    fclose(fp);
    return 0;
}