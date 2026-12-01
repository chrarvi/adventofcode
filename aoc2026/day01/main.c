// gcc -I ../include -o main main.c && ./main input.txt

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "sv.h"

#define BUFFER_LEN 1024000
char BUFFER[BUFFER_LEN];

typedef struct {
    int id;
    int count;
} Pair;
#define COUNTS_SIZE 1024
Pair COUNTS[COUNTS_SIZE];

int cmp_pair(const void *a, const void *b) {
    Pair* x = (Pair*)a;
    Pair* y = (Pair*)b;

    if (x->count < y->count)
        return 1;
    if (x->count > y->count)
        return -1;
    return 0;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Missing arg <path/to/input.txt>");
        return 1;
    }
    char *input_path = argv[1];
    
    FILE* file = fopen(input_path, "r");
    if (file == NULL) {
        printf("Failed to open file.\n");
        return 1;
    }

    if (fseek(file, 0L, SEEK_END) != 0) return 1;

    size_t len = ftell(file);

    if (fseek(file, 0L, SEEK_SET)) return 1;

    if (fread(&BUFFER, sizeof(*BUFFER), len, file) != len) {
        printf("Failed to read file!\n");
        return 1;
    };

    memset(COUNTS, 0, COUNTS_SIZE);
    StringView sv = sv_from_parts(BUFFER, len);
    int num_unique_id = 0;
    while (sv.count > 0) {
        int id = (int)sv_chop_u64(&sv);
        sv_chop_by_delim(&sv, '\n');

        if (COUNTS[id].count == 0) num_unique_id += 1;
        COUNTS[id].count += 1;
        COUNTS[id].id = id;
    }

    qsort(&COUNTS, COUNTS_SIZE, sizeof(*COUNTS), cmp_pair);

    uint64_t p1_answer = COUNTS[0].id*COUNTS[1].id*COUNTS[2].id;
    printf("Part 1: %lld\n", p1_answer);

    for (int i = 0; i < COUNTS_SIZE; ++i) {
        printf("%d: %lu: %lu\n", i, COUNTS[i].id, COUNTS[i].count);
    }
    uint64_t p2_answer = COUNTS[num_unique_id-1].id*COUNTS[num_unique_id-2].id*COUNTS[num_unique_id-3].id;
    printf("Part 2: %lld\n", p2_answer);


}
