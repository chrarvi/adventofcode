
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "sv.h"

#define BUFFER_LEN 1024
char BUFFER[BUFFER_LEN];

// roygbv...
static const char* waypoints = "roygbv";

int read_entire_file(const char* filepath, char *buf, size_t buf_size) {
    FILE* file = fopen(filepath, "r");
    if (file == NULL) {
        printf("Failed to open file.\n");
        return -1;
    }

    if (fseek(file, 0L, SEEK_END) != 0) return -1;

    size_t len = ftell(file);
    if (buf_size < len) {
        printf("Buffer is too small!\n");
        return -1;
    }

    if (fseek(file, 0L, SEEK_SET)) return -1;

    if (fread(buf, sizeof(*buf), len, file) != len) {
        printf("Failed to read file!\n");
        return -1;
    };

    return len;
}

int part1_solve(StringView sv) {
    int dist = 0;
    int cur = 0;  // red
    int l = strlen(waypoints);
    for (size_t i = 0; i < sv.count; ++i) {
        const char* dest_ptr = strchr(waypoints, sv.data[i]);
        assert(dest_ptr != NULL);
        int dest = (int)(dest_ptr - waypoints);
        int diff = dest - cur;
        if (diff > 0) {
            dist += diff;
        } else {  // diff negative
            dist += l + diff;
        }
        cur = dest;
        printf("%c\n", sv.data[i]);
    }
    return dist;
}

int dist_to_color(char dest, char origin) {
    const char* dest_ptr = strchr(waypoints, dest);
    const char* start_ptr = strchr(waypoints, origin);

    int dest_idx = (int)(dest_ptr - waypoints);
    int start_idx = (int)(start_ptr - waypoints);
    return (dest_idx - start_idx + 6) % 6;
}

int cmp_dist_to_a(const void *a, const void *b) {
    char x = *(char*)a;
    char y = *(char*)b;

    int x_dist = dist_to_color('r', x);
    int y_dist = dist_to_color('r', y);

    return x_dist - y_dist;
}

int part2_solve(StringView sv) {
    // roygbv...
    // The sort is deterministic
    //
    // vrvbvg
    // Starting from r: best next option is to compute distances
    // r - 6
    // o - 1
    // y - 2
    // g - 3
    // b - 4
    // v - 5
    // Hence we should always pick the same color if it is available as the previous one.
    // If it is not available, we go to the next one: v
    // If v is not available, next to try is b and so on.
    // So sort the input string in the above order
    qsort(sv.data, sv.count, sizeof(*sv.data), cmp_dist_to_a);
    return part1_solve(sv);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Missing arg <path/to/input.txt>");
        return 1;
    }
    char *input_path = argv[1];
    int len = read_entire_file(input_path, BUFFER, BUFFER_LEN);
    if (len < 0) return 1;

    StringView sv = sv_trim(sv_from_parts(BUFFER, len));
    int part1 = part1_solve(sv);
    printf("Part1: %d\n", part1);

    int part2 = part2_solve(sv);
    printf("Part2: %d\n", part2);

    return 0;
}
