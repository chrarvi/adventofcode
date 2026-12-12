
#include "sv.h"
#include <assert.h>
#include <stdio.h>

#define BUFFER_LEN 1024 * 100
char BUFFER[BUFFER_LEN];

// roygbv...
static const char *waypoints = "roygbv";

int read_entire_file(const char *filepath, char *buf, size_t buf_size) {
    FILE *file = fopen(filepath, "r");
    if (file == NULL) {
        fprintf(stderr, "ERR: Failed to open file.\n");
        return -1;
    }

    if (fseek(file, 0L, SEEK_END) != 0)
        return -1;

    size_t len = ftell(file);
    if (buf_size < len) {
        fprintf(stderr, "ERR: Buffer is too small!\n");
        return -1;
    }

    if (fseek(file, 0L, SEEK_SET))
        return -1;

    if (fread(buf, sizeof(*buf), len, file) != len) {
        fprintf(stderr, "ERR: Failed to read file!\n");
        return -1;
    };

    return len;
}

size_t part1_axisaligned_solve(StringView sv, size_t width_nl, size_t height) {
    size_t n_squares = 0;
    for (size_t y = 0; y < height; ++y) {
        for (size_t x = 0; x < width_nl; ++x) {
            char p0 = sv.data[y * width_nl + x];
            if (p0 != '#')
                continue;

            for (size_t p = 1; x + p < width_nl && y + p < height; ++p) {
                char p1 = sv.data[y * width_nl + (x + p)];
                char p2 = sv.data[(y + p) * width_nl + x];
                char p3 = sv.data[(y + p) * width_nl + (x + p)];

                if (p1 == '#' && p2 == '#' && p3 == '#') {
                    n_squares += 1;
                }
            }
        }
    }
    return n_squares;
}

size_t part2_rot_solve(StringView sv, size_t width, size_t height) {
    size_t n_squares = 0;
    size_t width_nl = width + 1;

    for (size_t y = 0; y < height; ++y) {
        for (size_t x = 0; x < width; ++x) {
            if (sv.data[y * width_nl + x] != '#')
                continue;

            for (size_t p = 1; p < width - x && p < height - y; ++p) {
                for (size_t q = 1; q <= x && q < height - y - p; ++q) {
                    char p1 = sv.data[(y + q) * width_nl + (x + p)];
                    char p2 = sv.data[(y + p) * width_nl + (x - q)];
                    char p3 = sv.data[(y + p + q) * width_nl + (x + p - q)];

                    if (p1 == '#' && p2 == '#' && p3 == '#') {
                        n_squares += 1;
                    }
                }
            }
        }
    }

    return n_squares;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "ERR: Missing arg <path/to/input.txt>");
        return 1;
    }
    char *input_path = argv[1];
    int len = read_entire_file(input_path, BUFFER, BUFFER_LEN);
    if (len < 0)
        return 1;

    StringView sv = sv_trim(sv_from_parts(BUFFER, len));
    char* first_nl = strchr(sv.data, '\n');
    assert(first_nl != NULL);
    size_t width = (size_t)(first_nl - sv.data);
    size_t height = (sv.count / width);
    assert(width != 0);
    assert(height != 0);
    size_t width_nl = width + 1;

    size_t part1 = part1_axisaligned_solve(sv, width_nl, height);
    printf("Part1: %ld\n", part1);

    size_t part2 = part2_rot_solve(sv, width, height);
    printf("Part2: %ld\n", part2 + part1);

    return 0;
}
