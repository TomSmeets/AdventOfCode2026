#pragma once
#include "error.h"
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
    check(fd >= 0);

    size_t read_size = read(fd, ptr, size);
    check(read_size == size);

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
    while(*lab) {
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
    char *end   = 0;
    for (;;) {
        u8 c = parse_peek(p);
        end = p->data;
        parse_next(p);
        if(c == '\n') break;
        if(c == 0) break;
    }
    return (String){
        .len = end - start,
        .cap = end - start,
        .data = start,
    };
}

