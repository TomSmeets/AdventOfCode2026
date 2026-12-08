// Copyright (c) 2026 - Tom Smeets <tom@tsmeets.nl>
// day05.h - Advent Of Code day 5
#pragma once
#include "parse.h"
#include "type.h"
#include <assert.h>

// start = 0
// [3] -> Appends '3' -> 0 -> 3 -> 33
// [*11] -> 123 -> 1353
// [/11] -> 16 -> 2
// [1->8] -> 101 -> 808
// [oct]  -> 123 -> 173
// [bksp] -> 123 -> 12
//
// buttons: [9] [*9] [/2] [1->9] [oct] [bksp]
// give all possible numbers (choose 3)

typedef enum {
    BUTTON_NONE,
    BUTTON_APPEND,  // [A]
    BUTTON_MUL,     // [*A]
    BUTTON_DIV,     // [/A]
    BUTTON_REPLACE, // [A->B]
    BUTTON_OCT,     // [oct]
    BUTTON_BKSP,    // [oct]
} ButtonType;

typedef struct {
    ButtonType type;
    i64 a;
    i64 b;
} Button;

static Button parse_button(Parse *p) {
    Button btn = {};
    assert(parse_next(p) == '[');

    char c = parse_peek(p);
    if (c == '*') {
        parse_next(p);
        btn.type = BUTTON_MUL;
        btn.a = parse_num(p);
    } else if (c == '/') {
        parse_next(p);
        btn.type = BUTTON_DIV;
        btn.a = parse_num(p);
    } else if (c == 'o') {
        parse_label(p, "oct");
        btn.type = BUTTON_OCT;
    } else if (c == 'b') {
        parse_label(p, "bksp");
        btn.type = BUTTON_BKSP;
    } else {
        btn.a = parse_num(p);
        if (parse_peek(p) == '-') {
            parse_label(p, "->");
            btn.type = BUTTON_REPLACE;
            btn.b = parse_num(p);
        } else {
            btn.type = BUTTON_APPEND;
        }
    }
    parse_label(p, "]");
    return btn;
}

static void button_show(Button *b) {
    if (b->type == BUTTON_NONE) {
        printf("None\n");
    } else if (b->type == BUTTON_APPEND) {
        printf("APPEND %ld\n", b->a);
    } else if (b->type == BUTTON_MUL) {
        printf("MUL %ld\n", b->a);
    } else if (b->type == BUTTON_DIV) {
        printf("DIV %ld\n", b->a);
    } else if (b->type == BUTTON_OCT) {
        printf("OCT\n");
    } else if (b->type == BUTTON_BKSP) {
        printf("BKSP\n");
    } else if (b->type == BUTTON_REPLACE) {
        printf("REPLACE %ld -> %ld\n", b->a, b->b);
    } else {
        assert(false);
    }
}

static i64 button_apply(Button *b, i64 input) {
    if (b->type == BUTTON_APPEND) {
        // [3] -> 0 -> 3 -> 33
        return input * 10 + b->a;
    } else if (b->type == BUTTON_MUL) {
        // [*11] -> 123 -> 1353
        return input * b->a;
    } else if (b->type == BUTTON_DIV) {
        // [/11] -> 16 -> 2
        return input / b->a;
    } else if (b->type == BUTTON_OCT) {
        // [oct]  -> 123 -> 173
        i64 output = 0;
        i64 mul = 1;
        for (;;) {
            if (input == 0) break;
            i64 mod = input % 8;
            output += mod * mul;
            input /= 8;
            mul *= 10;
        }
        return output;
    } else if (b->type == BUTTON_BKSP) {
        // [bksp] -> 123 -> 12
        return input / 10;
    } else if (b->type == BUTTON_REPLACE) {
        // [1->8] -> 101 -> 808
        i64 output = 0;
        i64 mul = 1;
        for (;;) {
            i64 mod = input % 10;
            if (mod == b->a) mod = b->b;
            output += mod * mul;
            input /= 10;
            mul *= 10;
            if (input == 0) break;
        }
        return output;
    } else {
        assert(false);
    }
}

typedef struct {
    u32 count;
    Button options[64];
} Button_Options;

static void parse_options(Button_Options *opts, Parse *p) {
    for (;;) {
        parse_whitespace(p);
        if (parse_peek(p) == 0) break;
        Button b = parse_button(p);
        assert(b.type != BUTTON_NONE);
        opts->options[opts->count++] = b;
        // button_show(&b);
        parse_whitespace(p);
    }
}

typedef struct {
    u32 count;
    i64 num[1024 * 32];
} Combos;

// Returns true when it is a new combo
static bool combo_add(Combos *cm, i64 num) {
    for (u32 i = 0; i < cm->count; ++i) {
        if (cm->num[i] == num) return false;
    }
    cm->num[cm->count++] = num;
    return true;
}

// Part 1
static void day05_count1(Button_Options *opts, Combos *combo, int num, int depth) {
    combo_add(combo, num);
    if (depth == 0) return;
    for (u32 i = 0; i < opts->count; ++i) {
        Button *btn = &opts->options[i];
        i64 num2 = button_apply(btn, num);
        day05_count1(opts, combo, num2, depth - 1);
    }
}

// Part 2
static void day05_count2(Button_Options *opts, Combos *combo, int num) {
    if (num >= 10000) return;
    if (!combo_add(combo, num)) return;

    for (u32 i = 0; i < opts->count; ++i) {
        Button *btn = &opts->options[i];
        i64 num2 = button_apply(btn, num);
        day05_count2(opts, combo, num2);
    }
}

static i64 combo_sum(Combos *combo) {
    i64 sum = 0;
    for (u32 i = 0; i < combo->count; ++i) {
        i64 num = combo->num[i];
        sum += num;
    }
    return sum;
}

static i64 day05_part1(char *input) {
    Parse p = {input};
    Button_Options opts = {};
    parse_options(&opts, &p);
    Combos combo = {};
    day05_count1(&opts, &combo, 0, 3);
    i64 sum = combo_sum(&combo);
    printf("Day5 Part1: %lu\n", sum);
    return sum;
}

static i64 day05_part2(char *input) {
    Parse p = {input};
    Button_Options opts = {};
    parse_options(&opts, &p);
    Combos combo = {};
    day05_count2(&opts, &combo, 0);
    i64 sum = combo_sum(&combo);
    printf("Day5 Part2: %lu\n", sum);
    return sum;
}

static void day05(void) {
    assert(button_apply(&(Button){.type = BUTTON_OCT}, 123) == 173);
    assert(button_apply(&(Button){.type = BUTTON_OCT}, 173) == 255);
    assert(button_apply(&(Button){.type = BUTTON_REPLACE, 1, 8}, 101) == 808);

    // Parse p = { "[9] [*9] [/2] [1->9] [oct] [bksp]" };

    Combos combo = {};
    assert(day05_part1("[9] [*9] [/2] [1->9] [oct] [bksp]") == 4268);
    assert(day05_part2("[9] [*9] [/2] [1->9] [oct] [bksp]") == 35332647);

    assert(day05_part1("[bksp] [0->3] [*6] [7] [oct] [*8] [1] [1->9] [/2]") == 14771);
    assert(day05_part2("[bksp] [0->3] [*6] [7] [oct] [*8] [1] [1->9] [/2]") == 43203833);
}
