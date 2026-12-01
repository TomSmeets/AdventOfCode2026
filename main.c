#include <unistd.h>
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long u64;

static char *read_file(char *input) {
    struct stat sb;
    stat(input, &sb);
    size_t cap = sb.st_size + 1;
    char *ptr = malloc(cap);
    int fd = open(input, O_RDONLY);
    size_t size = read(fd, ptr, cap - 1);
    if(size >= cap) return 0;
    if(size < 0) return 0;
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
  if (parse_peek(p) == 0)
    return;
  p->data++;
}

static u32 parse_num(Parse *p) {
    u32 num = 0;
    for(;;) {
        u8 c = parse_peek(p);
        if(!(c >= '0' && c <= '9')) break;
        num = num*10 + c - '0';
        parse_next(p);
    }
    return num;
}

static void parse_whitespace(Parse *p) {
    for(;;) {
        u8 c = parse_peek(p);
        if(!(c == ' ' || c == '\n')) break;
        parse_next(p);
    }
}

#define MAX_NUMS 1000

int main(int argc, char **argv) {
    if(argc < 2) {
        printf("Usage: main [FILE]\n");
        return 1;
    }

    char *data = read_file(argv[1]);
    if(!data)
      return 1;

    u32 counts[MAX_NUMS] = {};
    Parse p = { data };
    parse_whitespace(&p);
    for(;;) {
        if(parse_peek(&p) == 0) break;
        u32 num = parse_num(&p);
        parse_whitespace(&p);
        printf("num: %d\n", num);
        assert(num < MAX_NUMS);
        counts[num]++;
    }

    u64 prod = 1;
    for(u32 j = 0; j < 3; ++j) {
        u32 max = 0;
        for(u32 i = 0; i < MAX_NUMS; ++i) {
            if(counts[i] > counts[max]) max = i;
        }
        printf("MAX: %d = %d\n", max, counts[max]);
        prod *= max;
        counts[max] = 0;
    }
    printf("P: %lu\n", prod);

    prod = 1;
    for(u32 j = 0; j < 3; ++j) {
        u32 min = 0;
        for(u32 i = 0; i < MAX_NUMS; ++i) {
            if(counts[i] == 0) continue;
            if(counts[i] < counts[min] || counts[min] == 0) min = i;
        }
        printf("Min: %d = %d\n", min, counts[min]);
        prod *= min;
        counts[min] = 0;
    }
    printf("P: %lu\n", prod);
    
    return 0;
}
