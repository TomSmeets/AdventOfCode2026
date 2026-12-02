#pragma once
#include "parse.h"
#include "type.h"

// train
// Farm Stop
//  Thunder
//
//
// waypoints: r,o,y,g,b,v
//

const u32 waypoint_count = 6;
const char waypoint_list[] = "roygbv";

// Part 1
static u64 travel1(const char *prog) {
    u64 res = 0;
    const char *p = prog;
    for (;;) {
        char c = *p++;
        if (c == 0) break;
        if (c == '\n') break;
        for (;;) {
            res++;
            if (waypoint_list[res % waypoint_count] == c) break;
        }
    }

    printf("Part 1: %s = %lu\n", prog, res);
    return res;
}

// Part 2
static u64 travel2(const char *prog) {
    u64 counts[6] = {};
    const char *p = prog;
    for (;;) {
        char c = *p++;
        if (c == 0) break;
        if (c == '\n') break;

        bool present = false;
        for (u32 i = 0; i < 6; ++i) {
            if (waypoint_list[i] != c) continue;
            counts[i]++;
            present = true;
            break;
        }

        if (!present) break;
    }

    u64 res = 0;
    u32 skip = 0;
    u32 pos = 0;
    for (u32 i = 0; i < 6; ++i) {
        u32 j = (6 - i) % 6;
        u32 dist = (j + 6 - pos) % 6;
        if (dist == 0) dist = 6;
        if (!counts[j]) continue;

        res += (counts[j] - 1) * 6 + dist;
        pos = j;
    }

    printf("Part 2: %s = %lu\n", prog, res);
    return res;
}

static void day02() {
    printf("==== Day 2 ====\n");

    char *data = fs_readfile("input/day02.txt");
    if (error) return;

    printf("Part1: \n");
    assert(travel1("roygbv") == 11);
    assert(travel1("vbgyor") == 30);
    assert(travel1("vvvvvv") == 35);
    assert(travel1(data) == 3798);

    printf("Part2: \n");
    assert(travel2("rybryb") == 32);
    assert(travel2("vrvbvg") == 33);
    assert(travel2("groovyyoyo") == 55);
    assert(travel2("roygbvroygbvroygbv") == 103);
    assert(travel2(data) == 6313);
}
