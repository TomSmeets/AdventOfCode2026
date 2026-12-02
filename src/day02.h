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

const u32 wayput_count = 6;
const char waypoints[] = "roygbv";

static u64 travel(const char *prog) {
    u64 res = 0;
    const char *p = prog;
    for (;;) {
        char c = *p++;
        if (c == 0) break;
        if (c == '\n') break;
        for (;;) {
            res++;
            if (waypoints[res % wayput_count] == c) break;
        }
    }
    printf("Travel %s = %lu\n", prog, res);
    return res;
}

static u64 travel2(const char *prog) {
    u64 counts[6] = {};
    const char *p = prog;
    for (;;) {
        char c = *p++;
        if (c == 0) break;
        if (c == '\n') break;

        bool present = false;
        for (u32 i = 0; i < 6; ++i) {
            if (waypoints[i] != c) continue;
            counts[i]++;
            present = true;
            break;
        }

        if (!present) break;
    }

    u64 res = 0;
    u32 skip = 0;
    // 6 -> 6 = 6
    //
    u32 pos = 0;
    for (u32 i = 0; i < 6; ++i) {
        u32 j = (6 - i) % 6;
        u32 dist = (j + 6 - pos) % 6;
        if (dist == 0) dist = 6;
        // printf("J: j=%u c=%u d=%u\n", j, counts[j], dist);
        if (!counts[j]) continue;

        res += (counts[j] - 1) * 6 + dist;
        // printf("J: res=%lu\n", res);
        pos = j;
    }

    printf("Travel2 %s = %lu\n", prog, res);
    return res;
}

static void day02() {
    printf("==== Day 2 ====\n");
    assert(travel("roygbv") == 11);
    assert(travel("vbgyor") == 30);
    assert(travel("vvvvvv") == 35);

    assert(travel2("rybryb") == 32);
    assert(travel2("vrvbvg") == 33);
    assert(travel2("groovyyoyo") == 55);
    assert(travel2("roygbvroygbvroygbv") == 103);

    char *data = read_file("input/day02.txt");
    if (!data) exit(1);
    printf("Part1: \n");
    assert(travel(data) == 3798);
    printf("Part2: \n");
    assert(travel2(data) == 6313);
}
