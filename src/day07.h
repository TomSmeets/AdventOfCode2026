#pragma once
#include "parse.h"
#include "rand.h"

typedef struct {
    String name;

    bool has_coords;
    i64 x;
    i64 y;
} Point;

typedef struct {
    enum {
        INSTR_None,
        INSTR_AT,
        INSTR_REL,
        INSTR_BETWEEN,
    } type;

    i64 x;
    i64 y;
    String name;
    String a;
    String b;
} Instr;

typedef struct {
    u32 instr_count;
    Instr instr[1024];
} Prog;

typedef struct {
    u32 point_count;
    Point point[1024];
} Points;

static Rand rng = {};

static void instr_add(Prog *prog, Instr instr) {
    prog->instr[prog->instr_count++] = instr;
}

static void instr_del(Prog *prog, u32 ix) {
    prog->instr[ix] = prog->instr[--prog->instr_count];
}

static Point *point_get(Points *pts, String name) {
    for (u32 i = 0; i < pts->point_count; ++i) {
        if (!str_eq(pts->point[i].name, name)) continue;
        return pts->point + i;
    }

    assert(pts->point_count < array_count(pts->point));
    pts->point[pts->point_count++] = (Point){
        .name = name,
        .x = rand_next(&rng) % 1024,
        .y = rand_next(&rng) % 1024,
    };
    return pts->point + pts->point_count - 1;
}

static void print_point(Point *p) {
    if (p->has_coords) {
        printf("%.*s is at %ld,%ld\n", p->name.len, p->name.data, p->x, p->y);
    } else {
        printf("%.*s is at ?,?\n", p->name.len, p->name.data);
    }
}
static void print_instr(Instr *instr, int ix) {
    if (instr->type == INSTR_AT) {
        printf("[%02d] %.*s is at %ld,%ld\n", ix, instr->name.len, instr->name.data, instr->x, instr->y);
    } else if (instr->type == INSTR_BETWEEN) {
        printf(
            "[%02d] %.*s is between %.*s and %.*s\n", ix, instr->name.len, instr->name.data, instr->a.len, instr->a.data, instr->b.len, instr->b.data
        );
    } else if (instr->type == INSTR_REL) {
        printf("[%02d] %.*s is %ld,%ld from %.*s\n", ix, instr->name.len, instr->name.data, instr->x, instr->y, instr->a.len, instr->a.data);
    } else {
        assert(false);
    }
}
static void day07_part1(char *path) {
    char *file = fs_readfile(path);
    Parse p = {file};

    Prog prg = {};
    while (parse_peek(&p)) {
        String word = parse_word(&p);
        parse_whitespace(&p);
        parse_label(&p, "is");
        parse_whitespace(&p);

        char next = parse_peek(&p);

        if (next == 'a') {
            parse_label(&p, "at");
            parse_whitespace(&p);
            i64 x = parse_i64(&p);
            assert(parse_next(&p) == ',');
            i64 y = parse_i64(&p);
            instr_add(&prg, (Instr){.type = INSTR_AT, .name = word, .x = x, .y = y});
        } else if (next == 'b') {
            parse_label(&p, "between");
            parse_whitespace(&p);
            String a = parse_word(&p);
            parse_whitespace(&p);
            parse_label(&p, "and");
            parse_whitespace(&p);
            String b = parse_word(&p);
            instr_add(&prg, (Instr){.type = INSTR_BETWEEN, .name = word, .a = a, .b = b});
        } else {
            i64 dx = parse_i64(&p);
            assert(parse_next(&p) == ',');
            i64 dy = parse_i64(&p);
            parse_whitespace(&p);
            parse_label(&p, "from");
            parse_whitespace(&p);
            String a = parse_word(&p);
            instr_add(&prg, (Instr){.type = INSTR_REL, .name = word, .x = dx, .y = dy, .a = a});
        }
        int ix = prg.instr_count - 1;
        print_instr(&prg.instr[ix], ix);
        parse_whitespace(&p);
    }

    printf("===========\n");

    Points pts = {};

    Point *x = point_get(&pts, str_from("X"));
    x->has_coords = 1;

    for (;;) {
        bool done = 1;
        for (u32 i = 0; i < prg.instr_count; ++i) {
            Instr *instr = prg.instr + i;
            if (instr->type == INSTR_None) continue;
            // print_instr(instr, i);

            if (instr->type == INSTR_AT) {
                Point *p = point_get(&pts, instr->name);
                assert(!p->has_coords);
                p->has_coords = 1;
                p->x = instr->x;
                p->y = instr->y;
                print_instr(instr, i);
                print_point(p);
                instr->type = INSTR_None;
                done = 0;
            } else if (instr->type == INSTR_BETWEEN) {
                Point *pa = point_get(&pts, instr->a);
                Point *pb = point_get(&pts, instr->b);
                Point *p = point_get(&pts, instr->name);

                // A -- P -- B
                if (pa->has_coords && pb->has_coords) {
                    // A -- . -- B
                    p->has_coords = 1;
                    p->x = (pa->x + pb->x) / 2;
                    p->y = (pa->y + pb->y) / 2;
                    print_instr(instr, i);
                    print_point(p);
                    instr->type = INSTR_None;
                    done = 0;
                } else if (pa->has_coords && p->has_coords) {
                    // A -- P -- ?
                    pb->has_coords = 1;
                    pb->x = pa->x + (p->x - pa->x) * 2;
                    pb->y = pa->y + (p->y - pa->y) * 2;
                    print_instr(instr, i);
                    print_point(pb);
                    instr->type = INSTR_None;
                    done = 0;
                } else if (pb->has_coords && p->has_coords) {
                    // ? -- P -- B
                    pa->has_coords = 1;
                    pa->x = pb->x + (p->x - pb->x) * 2;
                    pa->y = pb->y + (p->y - pb->y) * 2;
                    print_instr(instr, i);
                    print_point(pa);
                    instr->type = INSTR_None;
                    done = 0;
                }
            } else if (instr->type == INSTR_REL) {
                Point *pa = point_get(&pts, instr->a);
                Point *p = point_get(&pts, instr->name);

                if (pa->has_coords) {
                    p->has_coords = 1;
                    p->x = pa->x + instr->x;
                    p->y = pa->y + instr->y;
                    print_instr(instr, i);
                    print_point(p);
                    instr->type = INSTR_None;
                    done = 0;
                } else if (p->has_coords) {
                    pa->has_coords = 1;
                    pa->x = p->x - instr->x;
                    pa->y = p->y - instr->y;
                    print_instr(instr, i);
                    print_point(pa);
                    instr->type = INSTR_None;
                    done = 0;
                }
            }
        }

        Point *p = point_get(&pts, str_from("SHOVEL"));

        if (done) {
            printf("==== DONE ====\n");

            for (u32 i = 0; i < pts.point_count; ++i) {
                Point *p = pts.point + i;
                if(p->has_coords) printf("%.*s,%ld,%ld\n", p->name.len, p->name.data, p->x, p->y);
            }
            // print_point(x);
            print_point(p);
            break;
        }
    }
}

static void day07(void) {
    day07_part1("input/day07.txt");
}
