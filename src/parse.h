#pragma once
#include "type.h"
#include <assert.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static char *read_file(char *input) {
    struct stat sb;
    stat(input, &sb);
    size_t cap = sb.st_size + 1;
    char *ptr = malloc(cap);
    int fd = open(input, O_RDONLY);
    size_t size = read(fd, ptr, cap - 1);
    if (size >= cap) return 0;
    if (size < 0) return 0;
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

static void parse_next(Parse *p) {
    if (parse_peek(p) == 0) return;
    p->data++;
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
