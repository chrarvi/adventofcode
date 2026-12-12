#include "sv.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_LEN (1024 * 100)
static char BUFFER[BUFFER_LEN];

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

bool pattern_length_works(StringView const *barcode, size_t pattern_len) {
    // should use scratch arena here instead maybe?
    char *slots = calloc(pattern_len, sizeof(*slots));
    if (slots == NULL) return false;

    for (size_t i = 0; i < barcode->count; ++i) {
        char c = barcode->data[i];

        if (c == '?') continue;

        size_t slot = i % pattern_len;

        if (slots[slot] == '\0') {
            slots[slot] = c;
        } else if (slots[slot] != c) {
            free(slots);
            return false;
        }
    }

    free(slots);
    return true;
}

size_t shortest_pattern(StringView const *barcode) {
    if (barcode->count == 0) return 0;

    for (size_t len = 1; len <= barcode->count; ++len) {
        if (pattern_length_works(barcode, len)) {
            return len;
        }
    }

    return barcode->count;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "ERR: Missing arg <path/to/input.txt>\n");
        return 1;
    }

    int input_len = read_entire_file(argv[1], BUFFER, sizeof(BUFFER));
    if (input_len < 0) {
        return 1;
    }

    char *part2_data = malloc((size_t)input_len);
    if (part2_data == NULL && input_len > 0) {
        fprintf(stderr, "ERR: Failed to allocate Part 2 buffer\n");
        return 1;
    }

    StringView input = sv_trim(sv_from_parts(BUFFER, (size_t)input_len));

    size_t part1_answer = 0;
    size_t part2_len = 0;
    while (input.count > 0) {
        StringView line = sv_chop_by_delim(&input, '\n');
        line = sv_trim(line);

        if (line.count == 0) {
            continue;
        }

        part1_answer += shortest_pattern(&line);

        // concatenate for part2
        memcpy(part2_data + part2_len, line.data, line.count);
        part2_len += line.count;
    }

    StringView part2_barcode = sv_from_parts(part2_data, part2_len);
    size_t part2_answer = shortest_pattern(&part2_barcode);

    printf("Part 1: %zu\n", part1_answer);
    printf("Part 2: %zu\n", part2_answer);

    free(part2_data);
    return 0;
}
