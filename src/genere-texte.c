#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define BUFFER_SIZE 8192

void print_usage(const char *prog_name) {
    fprintf(stderr, "Usage: %s <length> <alphabet_size>\n", prog_name);
    fprintf(stderr, "  length: Positive integer, length of the text to generate.\n");
    fprintf(stderr, "  alphabet_size: Positive integer (1-26), size of the alphabet (e.g., 2 = {a, b}).\n");
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        print_usage(argv[0]);
        return 1;
    }

    long length = strtol(argv[1], NULL, 10);
    int alpha_size = atoi(argv[2]);

    if (length <= 0) {
        fprintf(stderr, "Error: length must be a positive integer.\n");
        return 1;
    }

    if (alpha_size <= 0 || alpha_size > 26) {
        fprintf(stderr, "Error: alphabet_size must be between 1 and 26.\n");
        return 1;
    }

    srand(time(NULL));

    char base = 'a';
    char buffer[BUFFER_SIZE];
    long remaining = length;
    
    while (remaining > 0) {
        int chunk = (remaining < BUFFER_SIZE) ? remaining : BUFFER_SIZE;
        for (int i = 0; i < chunk; i++) {
            buffer[i] = base + (rand() % alpha_size);
        }
        fwrite(buffer, 1, chunk, stdout);
        remaining -= chunk;
    }

    return 0;
}
