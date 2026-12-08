// Copyright (c) 2026 - Tom Smeets <tom@tsmeets.nl>
// day01.h - Advent Of Code day 1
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
        min_prod *= min;
        max_prod *= max;
        counts[max] = 0;
        counts[min] = 0;
    }
    printf("Day1 Part1: %lu\n", max_prod);
    printf("Day1 Part2: %lu\n", min_prod);
    assert(max_prod == 50516100);
    assert(min_prod == 65444400);
}
