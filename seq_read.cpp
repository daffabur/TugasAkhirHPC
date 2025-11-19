#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BLOCK_SIZE 1048576 // 1 MB

int main() {
    FILE *fp = fopen("testfile.bin", "rb");
    if (!fp) {
        perror("File open failed");
        return 1;
    }

    // Hitung ukuran file dulu
    if (fseek(fp, 0L, SEEK_END) != 0) {
        perror("fseek failed");
        fclose(fp);
        return 1;
    }

    long file_size = ftell(fp);
    if (file_size < 0) {
        perror("ftell failed");
        fclose(fp);
        return 1;
    }
    rewind(fp); // balik lagi ke awal file

    char *buffer = malloc(BLOCK_SIZE);
    if (!buffer) {
        perror("malloc failed");
        fclose(fp);
        return 1;
    }

    clock_t start = clock();

    size_t bytes_read;
    long total_read = 0;

    while ((bytes_read = fread(buffer, 1, BLOCK_SIZE, fp)) > 0) {
        total_read += bytes_read;
    }

    clock_t end = clock();
    fclose(fp);
    free(buffer);

    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    double file_size_mb = (double)total_read / (1024.0 * 1024.0);
    double throughput = file_size_mb / time_taken;

    printf("File size: %.2f MB\n", file_size_mb);
    printf("Sequential Read Speed: %.2f MB/s\n", throughput);

    return 0;
}