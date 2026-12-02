#pragma once
#include "error.h"
#include "parse.h"
#include "type.h"

#define MAX_NUMS 1000

static void day01() {
    printf("==== Day 1 ====\n");

    char *data = fs_readfile("input/day01.txt");
    if (error) return;

    u32 counts[MAX_NUMS] = {};
    Parse p = {data};
    parse_whitespace(&p);
    for (;;) {
        if (parse_peek(&p) == 0) break;
        u32 num = parse_num(&p);
        parse_whitespace(&p);
        printf("num: %d\n", num);
        assert(num < MAX_NUMS);
        counts[num]++;
    }

    u64 min_prod = 1;
    u64 max_prod = 1;
    for (u32 j = 0; j < 3; ++j) {
        u32 max = 0;
        u32 min = 0;
        for (u32 i = 0; i < MAX_NUMS; ++i) {
            if (counts[i] == 0) continue;
            if (counts[i] > counts[max]) max = i;
            if (counts[i] < counts[min] || counts[min] == 0) min = i;
        }
        printf("Min: %d = %d\n", min, counts[min]);
        printf("MAX: %d = %d\n", max, counts[max]);
        min_prod *= min;
        max_prod *= max;
        counts[max] = 0;
    }
    printf("Part1: %lu\n", max_prod);
    printf("Part2: %lu\n", min_prod);
}
