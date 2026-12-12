
#include <assert.h>
#include <stdio.h>
#include "sv.h"

#define BUFFER_LEN 1024*100
char BUFFER[BUFFER_LEN];

// roygbv...
static const char* waypoints = "roygbv";

int read_entire_file(const char* filepath, char *buf, size_t buf_size) {
    FILE* file = fopen(filepath, "r");
    if (file == NULL) {
        fprintf(stderr, "ERR: Failed to open file.\n");
        return -1;
    }

    if (fseek(file, 0L, SEEK_END) != 0) return -1;

    size_t len = ftell(file);
    if (buf_size < len) {
        fprintf(stderr, "ERR: Buffer is too small!\n");
        return -1;
    }

    if (fseek(file, 0L, SEEK_SET)) return -1;

    if (fread(buf, sizeof(*buf), len, file) != len) {
        fprintf(stderr, "ERR: Failed to read file!\n");
        return -1;
    };

    return len;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "ERR: Missing arg <path/to/input.txt>");
        return 1;
    }
    char *input_path = argv[1];
    int len = read_entire_file(input_path, BUFFER, BUFFER_LEN);
    if (len < 0) return 1;

    size_t height = 0;
    size_t width = 0;

    StringView sv = sv_trim(sv_from_parts(BUFFER, len));
    for (size_t x = 0; x < sv.count; ++x) {
        if (sv.data[x] == '\n') {
            width = x;
            break;
        }
    }
    height = (sv.count / width);
    assert(width != 0);
    assert(height != 0);

    size_t width_nl = width+1;

    size_t n_squares = 0;
    for (size_t y = 0; y < height; ++y) {
        for (size_t x = 0; x < width_nl; ++x) {
            char p0 = sv.data[y * width_nl + x];
            if (p0 != '#') continue;

            for (size_t p = 1; x+p < width_nl && y+p < height; ++p) {
                char p1 = sv.data[y*width_nl + (x+p)];
                char p2 = sv.data[(y+p)*width_nl + x];
                char p3 = sv.data[(y+p)*width_nl + (x+p)];

                printf("%d, %d, %d, %c,%c,%c,%c\n", x, y, p, p0, p1, p2, p3);

                if (p1 == '#' && p2 == '#' && p3 == '#') {
                    n_squares += 1;
                }
            }
        }
    }

    printf("Part1: %ld\n", n_squares);

    return 0;
}
