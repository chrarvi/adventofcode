#include "sv.h"
#include <assert.h>
#include <stdio.h>

#define BUFFER_LEN 1024*100
char BUFFER[BUFFER_LEN];

static const char* colors = "roygbv";
static const size_t colors_size = 6;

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

bool validate_pattern(StringView const *pattern, StringView const *code) {
    for (size_t i = 0; i < code->count; ++i) {
        size_t pattern_idx = i % pattern->count;
        char p = pattern->data[pattern_idx];
        char c = code->data[i];
        if (c != '?' && p != c) {
            return false;
        }
    }
    return true;
}

bool search_length(StringView *pattern, StringView const *code, size_t target_length, size_t pos) {
    if (pos == target_length) {
        pattern->count = target_length;
        return validate_pattern(pattern, code);
    }

    pattern->count = pos + 1;

    for (size_t i = 0; i < colors_size; ++i) {
        pattern->data[pos] = colors[i];

        if (search_length(pattern, code, target_length, pos + 1)) {
            return true;
        }
    }

    pattern->count = pos;
    return false;
}

size_t search_patterns(StringView *pattern, StringView const *code) {
    if (code->count == 0) return 0;

    for (size_t length = 1; length <= code->count; ++length) {
        if (search_length(pattern, code, length, 0)) {
            return length;
        }
    }

    pattern->count = 0;
    return 0;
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
    
    char pattern_buf[8] = "rgb";
    StringView pattern_sv = sv_from_parts(pattern_buf, 0);

    size_t part1_answer = 0;
    while(sv.count > 0) {
        StringView line_sv = sv_chop_by_delim(&sv, '\n');
        pattern_sv.count = 0;
        part1_answer += search_patterns(&pattern_sv, &line_sv);
    }
    printf("Part 1: %ld\n", part1_answer);

    return 0;
}
