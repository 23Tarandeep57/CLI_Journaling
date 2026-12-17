#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

// reversible byte mangling, NOT cryptographic encryption yet O_<
int mangle_file(const char *input, const char *output, int decrypt) {
    FILE *in = fopen(input, "rb");
    if (!in) { 
        perror(input); 
    return -1; 
    }

    int fd = open(output, O_WRONLY | O_CREAT | O_EXCL, 0600);
    if (fd < 0) { 
        perror(output); 
        fclose(in); 
        return -1; 
    }

    FILE *out = fdopen(fd, "wb");
    if (!out) { 
        perror("fdopen"); 
        close(fd); 
        unlink(output); 
        fclose(in); 
        return -1; 
    }

    uint8_t buf[8192];
    size_t n;
    int result = 0;
    unsigned int offset = decrypt ? 248u : 8u;
    while ((n = fread(buf, 1, sizeof(buf), in)) != 0) {
        for (size_t i = 0; i < n; ++i)
            buf[i] = (uint8_t)(buf[i] + offset);
        if (fwrite(buf, 1, n, out) != n) { result = -1; break; }
    }
    if (ferror(in) || fclose(in) != 0 || fclose(out) != 0) result = -1;
    if (result) { fprintf(stderr, "File transformation failed\n"); unlink(output); }
    return result;
}

int main(int argc, char *argv[]) {
    if (argc != 4 || (strcmp(argv[1], "-e") && strcmp(argv[1], "-d"))) {
        fprintf(stderr, "Usage: %s -e|-d INPUT OUTPUT\n", argv[0]);
        return 1;
    }
    return mangle_file(argv[2], argv[3], strcmp(argv[1], "-d") == 0) != 0;
}
