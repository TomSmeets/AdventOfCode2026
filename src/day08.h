// Copyright (c) 2026 - Tom Smeets <tom@tsmeets.nl>
// day08.h - Advent Of Code day 8
#pragma once
#include "assert.h"
#include "parse.h"
#include "type.h"
#include <stdio.h>

typedef struct {
    u32 len;
    char data[1024 * 16];
} Code;

static void code_add_char(Code *code, char data) {
    assert(code->len < array_count(code->data));
    code->data[code->len++] = data;
}

static void code_add_str(Code *code, char *data) {
    while (*data) code_add_char(code, *data++);
}

static void code_print(Code *code) {
    printf("%.*s\n", code->len, code->data);
}

static void code_extend(Code *code, u32 len) {
    for (u32 i = 0;; ++i) {
        if (code->len >= len) break;
        for (u32 j = 0; j < i + 1; ++j) {
            code_add_char(code, code->data[i * 2 - j]);
        }
    }
}

static u8 code_read(Code *code, u64 offset) {
    // 01234
    // 01234 0
    // 01234 0 21
    // 01234 0 21 432
    // 01234 0 21 432 2043
    // 01234 0 21 432 2043 41204
    // 01234 0 21 432 2043 41204 234120
    // 01234 0 21 432 2043 41204 234120 0223412
    // 01234 0 21 432 2043 41204 234120 0223412 34022341
    // 01234 0 21 432 2043 41204 234120 0223412 34022341 143402234
    // 01234 0 21 432 2043 41204 234120 0223412 34022341 143402234 0214340223
    // 01234 0 21 432 2043 41204 234120 0223412 34022341 143402234 0214340223 24021434022
    //       1 22 333 4444 55555 666666 7777777 88888888 999999999 0000000000 11111111111
    while (offset >= code->len) {
        u64 i = 0;
        u64 o = code->len;
        for (;;) {
            if (o >= offset) break;
            i++;
            o += i + 1;
        }
        offset = i + o - offset;
    }
    return code->data[offset];
}

static void code_check(int part, char *input, u64 start, u64 len, char *check) {
    Code code = {};
    code_add_str(&code, input);

    char result[1024];
    assert(len < array_count(result));
    for (u64 i = 0; i < len; ++i) {
        char c = code_read(&code, i + start - 1);
        result[i] = c;
    }
    result[len] = 0;
    printf("Day07 Part%d: %s\n", part, result);
    assert(strcmp(result, check) == 0);
}

static void day08(void) {
    code_check(1, "wjckrnfd", 1676, 16, "wdkcfnrkwdfnrjcr");
    code_check(2, "wjckrnfd", 1676 + 100000000000000, 16, "ffckrjcwdrnrjcwd");
}
