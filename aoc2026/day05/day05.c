
#include "sv.h"
#include <stdint.h>
#include <stdio.h>
#include <assert.h>
#define HT_IMPLEMENTATION
#include "ht.h"

#define BUFFER_LEN (1024)
static char BUFFER[BUFFER_LEN];

typedef Ht(int, int) Set;

typedef enum {
    DIGIT = 0,
    MUL,
    DIV,
    CONVERT,
    OCT,
    BKSP,
} OpTag;

typedef struct {
    OpTag tag;
    int operand1;
    int operand2;
} Op;

typedef struct {
  Op *data;
  size_t count;
} OpArray;

#define MAX_DISPLAY 9999

OpArray parse_ops(StringView *raw) {
    OpArray ops = {};
    ops.data = malloc(sizeof(Op) * 100);

    while (raw->count > 0) {
        StringView op_sv = sv_chop_by_delim(raw, ' ');
        assert(op_sv.data[0] == '[');
        char c0 = op_sv.data[1];

        if (c0 == 'o') { // [oct]
            ops.data[ops.count++] = (Op){ .tag = OCT };
        } else if (c0 == 'b') { // [bksp]
            ops.data[ops.count++] = (Op){ .tag = BKSP };
        } else if (isdigit(c0)) {
            char c1 = op_sv.data[2];
            if (c1 == '-') { // [A->B]
                char c2 = op_sv.data[4];
                ops.data[ops.count++] = (Op){ 
                    .tag = CONVERT,
                    .operand1 = (int)(c0 - '0'),
                    .operand2 = (int)(c2 - '0'),
                };
            } else if (c1 == ']') { // [A]
                ops.data[ops.count++] = (Op){ 
                    .tag = DIGIT,
                    .operand1 = (int)(c0 - '0'),
                };
            }
        } else if (c0 == '/') {  // [/A]
            char c1 = op_sv.data[2];
            ops.data[ops.count++] = (Op){ 
                .tag = DIV,
                .operand1 = (int)(c1 - '0'),
            };
        } else if (c0 == '*') {  // [*A]
            char c1 = op_sv.data[2];
            ops.data[ops.count++] = (Op){ 
                .tag = MUL,
                .operand1 = (int)(c1 - '0'),
            };
        }
    }
    return ops;
}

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


int dec_to_octal(int a) {
    int value = a;
    int octal = 0;
    int place = 1;
    while (value > 0) {
        octal += (value % 8) * place;
        value /= 8;
        place *= 10;
    }
    return octal;
}

int replace_digit(int a, int from, int to) {
    int result = 0;
    int place = 1;
    if (a == 0) return from == 0 ? to : 0;
    while (a > 0) {
        int digit = a % 10;
        if (digit == from) digit = to;
        result += digit * place;
        place *= 10;
        a /= 10;
    }
    return result;
}

int evaluate_op(int state, Op op, uint8_t* flags) {
    int out;
    switch (op.tag) {
        case DIGIT:
            out = state * 10 + op.operand1;
            break;
        case MUL:
            out = state * op.operand1;
            break;
        case DIV:
            out = state / op.operand1;
            break;
        case CONVERT:
            out = replace_digit(state, op.operand1, op.operand2);
            break;
        case OCT:
            out = dec_to_octal(state);
            break;
        case BKSP:
            out = state / 10;
            break;
        default:
            break;
    }
    return out;
}

void fill_unique_numbers_rec(OpArray const *ops, int state, Set *ht, size_t depth, size_t max_depth) {
    if (depth > max_depth) return;
    *ht_put(ht, state) += 1;
    for (size_t i = 0; i < ops->count; ++i) {
        Op op = ops->data[i];
        uint8_t flags = 0;
        int next_state = evaluate_op(state, op, &flags);
        fill_unique_numbers_rec(ops, next_state, ht, depth+1, max_depth);
    }
}

void fill_unique_numbers(OpArray const *ops, Set *ht, size_t max_depth) {
    return fill_unique_numbers_rec(ops, 0, ht, 0, max_depth);
}

void fill_unique_numbers_overflow_rec(OpArray const *ops, int state, Set *ht, int overflow) {
    if (state > overflow || state < 0) return;
    if (ht_find(ht, state) != NULL) return;

    *ht_put(ht, state) = 1;

    for (size_t i = 0; i < ops->count; ++i) {
        uint8_t flags = 0;
        int next_state = evaluate_op(state, ops->data[i], &flags);

        fill_unique_numbers_overflow_rec(ops, next_state, ht, overflow);
    }
}

void fill_unique_numbers_overflow(OpArray const *ops, Set *ht, int overflow) {
    return fill_unique_numbers_overflow_rec(ops, 0, ht, overflow);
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

    StringView raw = sv_trim(sv_from_parts(BUFFER, (size_t)input_len));
    OpArray ops = parse_ops(&raw);
    Set ht = {};

    // PART1
    fill_unique_numbers(&ops, &ht, 3);
    int part1_answer = 0;
    ht_foreach(value, &ht) {
        part1_answer += ht_key(&ht, value);
    }

    // PART2
    ht_reset(&ht);
    fill_unique_numbers_overflow(&ops, &ht, MAX_DISPLAY);
    int part2_answer = 0;
    ht_foreach(value, &ht) {
        part2_answer += ht_key(&ht, value);
    }
    printf("Part2: %d\n", part2_answer);

    ht_free(&ht);
    free(ops.data);
    return 0;
}
