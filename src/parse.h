// Copyright (c) 2026 - Tom Smeets <tom@tsmeets.nl>
// parse.h - Parsing helpers
#pragma once
#include "type.h"
#include <assert.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static char *fs_readfile(char *input) {
    struct stat sb;
    stat(input, &sb);

    size_t size = sb.st_size;
    char *ptr = malloc(size + 1);

    int fd = open(input, O_RDONLY);
    assert(fd >= 0);

    size_t read_size = read(fd, ptr, size);
    assert(read_size == size);

    ptr[size] = 0;
    return ptr;
}

// Parser
typedef struct {
    char *data;
} Parse;

static u8 parse_peek(Parse *p) {
    return *p->data;
}

static u8 parse_next(Parse *p) {
    u8 ret = parse_peek(p);
    if (ret) p->data++;
    return ret;
}

static void parse_label(Parse *p, char *lab) {
    while (*lab) {
        assert(parse_next(p) == *lab++);
    }
}

static u32 parse_num(Parse *p) {
    u32 num = 0;
    for (;;) {
        u8 c = parse_peek(p);
        if (!(c >= '0' && c <= '9')) break;
        num = num * 10 + c - '0';
        parse_next(p);
    }
    return num;
}

static u64 parse_u64(Parse *p) {
    u64 num = 0;
    for (;;) {
        u8 c = parse_peek(p);
        if (!(c >= '0' && c <= '9')) break;
        num = num * 10 + c - '0';
        parse_next(p);
    }
    return num;
}

static i64 parse_i64(Parse *p) {
    u8 c = parse_peek(p);
    if (c == '+') {
        parse_next(p);
        return (i64)parse_u64(p);
    } else if (c == '-') {
        parse_next(p);
        return -(i64)parse_u64(p);
    } else {
        return (i64)parse_u64(p);
    }
}

static void parse_whitespace(Parse *p) {
    for (;;) {
        u8 c = parse_peek(p);
        if (!(c == ' ' || c == '\n')) break;
        parse_next(p);
    }
}

typedef struct {
    u32 len;
    u32 cap;
    char *data;
} String;

static String parse_line(Parse *p) {
    char *start = p->data;
    char *end = 0;
    for (;;) {
        u8 c = parse_peek(p);
        end = p->data;
        parse_next(p);
        if (c == '\n') break;
        if (c == 0) break;
    }
    return (String){
        .len = end - start,
        .cap = end - start,
        .data = start,
    };
}

static String parse_word(Parse *p) {
    char *start = p->data;
    char *end = 0;
    for (;;) {
        u8 c = parse_peek(p);
        end = p->data;
        parse_next(p);
        if (c == '\n') break;
        if (c == ' ') break;
        if (c == 0) break;
    }
    return (String){
        .len = end - start,
        .cap = end - start,
        .data = start,
    };
}

static bool str_eq(String s, String s2) {
    if (s.len != s2.len) return false;
    for (u32 i = 0; i < s.len; ++i) {
        if (s.data[i] != s2.data[i]) return false;
    }
    return true;
}

static String str_from(char *data) {
    return (String){.len = strlen(data), .data = data};
}

static bool str_eq2(String s, char *cmp) {
    return str_eq(s, (String){.len = strlen(cmp), .data = cmp});
}
