#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BLOCK_SIZE 4096   // 4 KB random read
#define NUM_OPERATIONS 500000  // jumlah operasi random

int main() {
    FILE *fp = fopen("testfile.bin", "rb");
    if (!fp) {
        perror("Cannot open file");
        return 1;
    }

    char buffer[BLOCK_SIZE];
    long file_size;

    fseek(fp, 0, SEEK_END);
    file_size = ftell(fp);
    long max_offset = file_size - BLOCK_SIZE;

    srand(time(NULL));

    clock_t start = clock();

    for (int i = 0; i < NUM_OPERATIONS; i++) {
        long offset = (rand() % max_offset);
        fseek(fp, offset, SEEK_SET);
        fread(buffer, BLOCK_SIZE, 1, fp);
    }

    clock_t end = clock();

    double duration = (double)(end - start) / CLOCKS_PER_SEC;
    double throughput = ((double)NUM_OPERATIONS * BLOCK_SIZE) / (1024 * 1024) / duration;

    printf("Random Read Throughput: %.2f MB/s\n", throughput);

    fclose(fp);
    return 0;
}