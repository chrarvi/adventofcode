
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "sv.h"

#define BUFFER_LEN 1024
char BUFFER[BUFFER_LEN];

// roygbv...
static const char* waypoints = "roygbv";

// a = indexof(cur) = 0
// b = indexof(next) = 1
// l = len(waypoints)
// diff = (int)b - (int)a;
// if diff >= 0 {
//   dist += diff;
// } else {  // diff negative
//   dist += l + diff;
// }
// cur = b

// path: obbvb
// roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
// ^ initial robot position
//
// roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
//  ^ robot travels distance 1 to next orange waypoint
//
// roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
//     ^ robot travels distance 3 to next blue waypoint
//
// roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
//           ^ robot travels distance 6 to next blue waypoint
//
// roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
//            ^ robot travels distance 1 to next violet waypoint
//
// roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
//                 ^ robot travels distance 5 to next blue waypoint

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

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Missing arg <path/to/input.txt>");
        return 1;
    }
    char *input_path = argv[1];
    int len = read_entire_file(input_path, BUFFER, BUFFER_LEN);
    if (len < 0) return 1;

    StringView sv = sv_trim(sv_from_parts(BUFFER, len));
    printf("%.*s\n", sv.count, sv.data);

    int dist = 0;
    int cur = 0;  // red
    int l = strlen(waypoints);
    for (size_t i = 0; i < sv.count; ++i) {
        char* dest_ptr = strchr(waypoints, sv.data[i]);
        assert(dest_ptr != NULL);
        int dest = (int)(dest_ptr - waypoints);
        int diff = dest - cur;
        if (diff > 0) {
            dist += diff;
        } else {  // diff negative
            dist += l + diff;
        }
        cur = dest;
        printf("wayp: %c\tcur: %d\tdist: %d\tdiff: %d\n", sv.data[i], cur, dist, diff);
    }

    return 0;
}
