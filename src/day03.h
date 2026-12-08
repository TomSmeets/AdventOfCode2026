// Copyright (c) 2026 - Tom Smeets <tom@tsmeets.nl>
// day03.h - Advent Of Code day 3
#pragma once
#include "parse.h"
#include "type.h"
#include <unistd.h>

#define MAX_X 200
#define MAX_Y 150

typedef struct {
    u32 sx;
    u32 sy;
    u32 pitch;
    char *data;
} Map;

static int count_map_sx(const char *map) {
    for (u32 i = 0;; i++) {
        char c = map[i];
        if (c == '\n' || c == 0) return i;
    }
}

static int count_map_sy(const char *map) {
    u32 sy = 0;
    for (u32 i = 0;; i++) {
        if (map[i] == 0) return sy;
        if (map[i] == '\n') sy++;
    }
}

static Map map_new(char *data) {
    Map map = {};
    map.sx = count_map_sx(data);
    map.sy = count_map_sy(data);
    map.pitch = map.sx + 1; // Per line increment (include newline)
    map.data = data;
    return map;
}

static bool map_is_tree(Map *map, int x, int y) {
    if (x < 0 || y < 0) return false;
    if (x >= map->sx || y >= map->sy) return false;
    return map->data[y * map->pitch + x] == '#';
}

static u32 map_count_squares(Map *map) {
    u32 count = 0;
    for (int y0 = 0; y0 < map->sy; ++y0) {
        for (int x0 = 0; x0 < map->sx; ++x0) {
            if (!map_is_tree(map, x0, y0)) continue;
            for (int i = 1;; ++i) {
                if (x0 + i >= map->sx) break;
                if (y0 + i >= map->sy) break;

                int x1 = x0 + i;
                int y1 = y0 + i;

                if (!map_is_tree(map, x1, y0)) continue;
                if (!map_is_tree(map, x0, y1)) continue;
                if (!map_is_tree(map, x1, y1)) continue;
                // printf("Square %dx%d+%d\n", x0, y0, i);
                count++;
            }
        }
    }
    return count;
}

// Part 2
static u32 map_count_squares2(Map *map) {
    u32 count = 0;
    for (int y0 = 0; y0 < map->sy; ++y0) {
        for (int x0 = 0; x0 < map->sx; ++x0) {
            if (!map_is_tree(map, x0, y0)) continue;
            for (int dy = 0; y0 + dy < map->sy; ++dy) {
                for (int dx = 1; x0 + dx < map->sx; ++dx) {
                    int x1 = x0 + dx;
                    int y1 = y0 + dy;

                    int x2 = x1 - dy;
                    int y2 = y1 + dx;

                    int x3 = x2 - dx;
                    int y3 = y2 - dy;

                    if (!map_is_tree(map, x1, y1)) continue;
                    if (!map_is_tree(map, x2, y2)) continue;
                    if (!map_is_tree(map, x3, y3)) continue;
                    // printf("Square %dx%d+%dx%d\n", x0, y0, dx, dy);
                    count++;
                }
            }
        }
    }
    return count;
}

static int day3_count(char *map_data) {
    Map map = map_new(map_data);
    // printf("Map:\n%s", map_data);
    // printf("Size %ux%u\n", map.sx, map.sy);

    u32 count = map_count_squares(&map);
    printf("Day3 Part1: %u\n", count);
    return count;
}

static int day3_count2(char *map_data) {
    Map map = map_new(map_data);
    // printf("Map:\n%s", map_data);
    // printf("Size %ux%u\n", map.sx, map.sy);

    u32 count = map_count_squares2(&map);
    printf("Day3 Part2: %u\n", count);
    return count;
}

static void day03(void) {
    assert(
        day3_count(
            "#...#\n"
            ".....\n"
            ".....\n"
            ".....\n"
            "#...#\n"
        ) == 1
    );

    assert(
        day3_count(
            ".#..#\n"
            ".....\n"
            ".....\n"
            ".#..#\n"
            ".....\n"
        ) == 1
    );

    assert(
        day3_count(
            "#..#\n"
            ".##.\n"
            ".##.\n"
            "#..#\n"
        ) == 2
    );

    assert(
        day3_count2(
            "#...#\n"
            ".....\n"
            ".....\n"
            ".....\n"
            "#...#\n"
        ) == 1
    );
    assert(
        day3_count2(
            ".#...\n"
            "....#\n"
            ".....\n"
            "#....\n"
            "...#.\n"
        ) == 1
    );
    assert(
        day3_count2(
            "#..#..#\n"
            ".......\n"
            ".......\n"
            "#..#..#\n"
            ".......\n"
            ".......\n"
            "#..#..#\n"
        ) == 6
    );
    assert(
        day3_count2(
            "#.###\n"
            ".##.#\n"
            "##.##\n"
            ".#.#.\n"
            ".##.#\n"
        ) == 5
    );
    assert(
        day3_count2(
            "#######\n"
            "#######\n"
            "#######\n"
            "#######\n"
            "#######\n"
            "#######\n"
            "#######\n"
        ) == 196
    );

    assert(day3_count(fs_readfile("input/day03.txt")) == 394);
    assert(day3_count2(fs_readfile("input/day03.txt")) == 1968);
}
