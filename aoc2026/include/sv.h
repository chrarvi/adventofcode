#ifndef SV_H_
#define SV_H_

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <ctype.h>

typedef struct {
    size_t count;
    const char *data;
} StringView;

StringView sv_from_parts(const char *buf, size_t count) {
    StringView sv = {};
    sv.count = count;
    sv.data = buf;
    return sv;
}

StringView sv_from_cstr(const char *cstr) {
    return sv_from_parts(cstr, strlen(cstr));
};

StringView sv_chop_by_delim(StringView *sv, char delim) {
    size_t i = 0;
    while (i < sv->count && sv->data[i] != delim) {
        i += 1;
    }

    StringView res = sv_from_parts(sv->data, i);
    if (i < sv->count) {
        sv->count -= i + 1;
        sv->data += i + 1;
    } else {
        sv->count -= i;
        sv->data += i;
    }

    return res;
}

uint64_t sv_chop_u64(StringView *sv) {
    uint64_t res = 0;
    while (sv->count > 0 && isdigit(*sv->data)) {
        res = res * 10 + *sv->data - '0';
        sv->count -= 1;
        sv->data += 1;
    }

    return res;
}

StringView sv_trim_left(StringView sv) {
    size_t i = 0;
    while (i < sv.count && isspace(sv.data[i])) {
        i+=1;
    }
    return sv_from_parts(sv.data+i, sv.count-i);
}

StringView sv_trim_right(StringView sv) {
    size_t i = 0;
    while (i < sv.count && isspace(sv.data[sv.count - i - 1])) {
        i+=1;
    }
    return sv_from_parts(sv.data, sv.count-i);
}

StringView sv_trim(StringView sv) {
    return sv_trim_right(sv_trim_left(sv));
}


#endif  // SV_H_
