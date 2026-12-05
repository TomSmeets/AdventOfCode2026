#pragma once
#include "type.h"
#include "parse.h"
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
    ButtonType  type;
    i64 a;
    i64 b;
} Button;

static void parse_label(Parse *p, char *lab) {
    while(*lab) {
        assert(parse_next(p) == *lab++);
    }
}


static Button parse_button(Parse *p) {
    Button btn = {};
    assert(parse_next(p) == '[');

    char c = parse_peek(p);
    if(c == '*') {
        parse_next(p);
        btn.type = BUTTON_MUL;
        btn.a    = parse_num(p);
    } else if (c=='/') {
        parse_next(p);
        btn.type = BUTTON_DIV;
        btn.a    = parse_num(p);
    } else if (c == 'o') {
        parse_label(p, "oct");
        btn.type = BUTTON_OCT;
    } else if (c == 'b') {
        parse_label(p, "bksp");
        btn.type = BUTTON_BKSP;
    } else {
        btn.a = parse_num(p);
        if(parse_peek(p) == '-') {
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
    if(b->type == BUTTON_NONE) {
        printf("None\n");
    } else if(b->type == BUTTON_APPEND) {
        printf("APPEND %ld\n", b->a);
    } else if(b->type == BUTTON_MUL) {
        printf("MUL %ld\n", b->a);
    } else if(b->type == BUTTON_DIV) {
        printf("DIV %ld\n", b->a);
    } else if(b->type == BUTTON_OCT) {
        printf("OCT\n");
    } else if(b->type == BUTTON_BKSP) {
        printf("BKSP\n");
    } else if(b->type == BUTTON_REPLACE) {
        printf("REPLACE %ld -> %ld\n", b->a, b->b);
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
        if(parse_peek(p) == 0) break;
        Button b = parse_button(p);
        assert(b.type != BUTTON_NONE);
        opts->options[opts->count++] = b;
        button_show(&b);
        parse_whitespace(p);
    }
}


typedef struct {
    u32 count;
    i64 num[1024*32];
} Combos;

static bool combo_add(Combos *cm, i64 num) {
    for(u32 i = 0; i < cm->count; ++i) {
        if(cm->num[i] == num)  return false;
    }
    cm->num[cm->count++] = num;
    return true;
}


static i64 button_apply(Button *b, i64 input) {
    if(b->type == BUTTON_NONE) {
        return input;
    } else if(b->type == BUTTON_APPEND) {
        return input * 10 + b->a;
    } else if(b->type == BUTTON_MUL) {
        return input * b->a;
    } else if(b->type == BUTTON_DIV) {
        return input / b->a;
    } else if(b->type == BUTTON_OCT) {
        i64 output = 0;
        i64 mul    = 1;
        for(;;) {
            if(input == 0) break;
            i64 mod = input % 8;
            output += mod * mul;
            input /= 8;
            mul *= 10;
        }
        return output;
    } else if(b->type == BUTTON_BKSP) {
        return input / 10;
    } else if(b->type == BUTTON_REPLACE) {
        i64 output = 0;
        i64 mul    = 1;
        for(;;) {
            i64 mod = input % 10;
            if (mod == b->a) mod = b->b;
            output += mod * mul;
            input /= 10;
            mul *= 10;
            if(input == 0) break;
        }
        return output;
    } else {
        assert(false);
    }
}


static void doit05(Button_Options *opts, Combos *combo, int num, int depth) {
    combo_add(combo, num);

    if(depth == 0) return;
    for(u32 i = 0; i < opts->count; ++i) {
        // printf("%d / %d\n", i, opts->count);
        Button *btn = &opts->options[i];
        // button_show(btn);

        i64 num2 = button_apply(btn, num);
        doit05(opts, combo, num2, depth - 1);
    }
}


static void doit05_2(Button_Options *opts, Combos *combo, int num) {
    if (!combo_add(combo, num)) return;

    // if(depth == 0) return;
    for(u32 i = 0; i < opts->count; ++i) {
        Button *btn = &opts->options[i];
        i64 num2 = button_apply(btn, num);
        if(num2 >= 10000) continue;
        doit05_2(opts, combo, num2);
    }
}

static void day05(void) {
    Parse p = { "[bksp] [0->3] [*6] [7] [oct] [*8] [1] [1->9] [/2]" };
    // Parse p = { "[9] [*9] [/2] [1->9] [oct] [bksp]" };

    assert(button_apply(&(Button){.type = BUTTON_OCT}, 123) == 173);
    assert(button_apply(&(Button){.type = BUTTON_OCT}, 173) == 255);
    assert(button_apply(&(Button){.type = BUTTON_REPLACE, 1, 8}, 101) == 808);

    Button_Options opts = {};
    parse_options(&opts, &p);

    Combos combo = {};
    doit05_2(&opts, &combo, 0);

    i64 sum = 0;
    for(u32 i = 0 ; i < combo.count; ++i) {
        i64 num = combo.num[i];
        sum += num;
        printf("[%d] %ld\n", i, num);
    }
    printf("Sum: %ld\n", sum);
}
