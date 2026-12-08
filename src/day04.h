// Copyright (c) 2026 - Tom Smeets <tom@tsmeets.nl>
// day04.h - Advent Of Code day 4
#pragma once
#include "error.h"
#include "parse.h"
#include "type.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static u32 matchlen(String *code, String *instr) {
    u32 i = 0;
    for (; i < code->len; ++i) {
        char c = code->data[i];
        if (c == '?') continue;
        if (c != instr->data[i % instr->len]) break;
    }
    return i;
}

static bool check_barcode(String *code, String *instr) {
    // printf("Check: %.*s %.*s\n", code->len, code->data, instr->len, instr->data);
    // printf("Len: %u\n", matchlen(code, instr));
    for (u32 i = 0; i < code->len; ++i) {
        char c = code->data[i];
        if (c == '?') continue;
        if (c != instr->data[i % instr->len]) return false;
    }
    // printf("Match: %.*s %.*s\n", code->len, code->data, instr->len, instr->data);
    return true;
}

typedef struct {

} Result;

static bool solve(String *code, String *instr, int depth) {
    if (instr->len == depth) {
        return check_barcode(code, instr);
    }

    u32 score = 0;
    // Skip instructions where the first part does not match
    if (instr->len > 1) {
        score = matchlen(code, instr);
        if (score < instr->len) return false;
    }

    char *opts = "roygbv";
    for (u32 i = 0; i < 6; ++i) {
        instr->data[instr->len++] = opts[i];
        if (solve(code, instr, depth)) return true;
        instr->len--;
    }

    return false;
}

#define DEPTH 1024
static int findcode1(String code) {
    char instr_buffer[DEPTH] = {};
    String instr = {};
    instr.data = instr_buffer;
    instr.len = 0;
    instr.cap = sizeof(instr_buffer);

    for (u32 i = 1; i < DEPTH; ++i) {
        if (i > 10) printf("Depth: %d\n", i);
        if (solve(&code, &instr, i)) return i;
    }

    assert(0);
    return 0;
}

static int findcode(char *code_buf) {
    String code = {};
    code.data = code_buf;
    code.len = strlen(code.data);
    code.cap = code.len;
    return findcode1(code);
}

static u32 checkcode(u32 code_len, char *code) {
    u8 instr[1024 * 16];

    // split int segments of length n
    // rest is ??
    // compare segments
    //

    // Consider segments of instruction length
    for (u32 instr_len = 1; instr_len < sizeof(instr) / sizeof(instr[0]); ++instr_len) {
        bool fail = false;
        // printf("ILen=%u\n", instr_len);

        // For each instruction, compare with code segments
        for (u32 i = 0; i < instr_len; ++i) {
            if (fail) break;
            u8 chr = '?';

            // Code segments are split into parts of instr_len
            for (u32 o = 0; o < code_len; o += instr_len) {
                char c = i + o < code_len ? code[i + o] : '?';

                // wildcard -> always ok
                if (c == '?') continue;

                // Same char -> ok
                if (c == chr) continue;

                // chr is still wildcard -> Ok, but make it specific
                if (chr == '?') {
                    chr = c;
                    continue;
                }

                // No match -> this entire instruction len does not work
                fail = true;
                break;
            }

            if (fail) break;
            instr[i] = chr;
        }

        if (!fail) {
            // printf("OK: %u %.*s\n", instr_len, instr_len, instr);
            return instr_len;
        }
    }
    return 0;
}

static u32 checkcode1(char *code) {
    return checkcode(strlen(code), code);
}

static void day04() {
    assert(checkcode1("rgbrgbrgbr") == 3);
    assert(checkcode1("bbbbbbbbbb") == 1);
    assert(checkcode1("o??v???y") == 5);
    assert(checkcode1("??bg?v??") == 4);

    char *input = fs_readfile("input/day04.txt");
    Parse p = {input};

    u64 count = 0;
    while (parse_peek(&p)) {
        String line = parse_line(&p);
        u32 count1 = checkcode(line.len, line.data);
        assert(count1 > 0);
        count += count1;
    }

    printf("Day4 Part1: %lu\n", count);
    assert(count == 8041);

    u32 j = 0;
    for (u32 i = 0;; ++i) {
        if (input[i] == '\n') continue;
        input[j++] = input[i];
        if (input[i] == 0) break;
    }

    u32 count2 = checkcode(strlen(input), input);
    printf("Day4 Part2: %d\n", count2);
    assert(count2 == 1601);
}
