#pragma once
#include "parse.h"
#include "rand.h"

typedef struct {
    String name;
    bool fixed;
    u32 n;
    f64 x;
    f64 y;
    f64 dx;
    f64 dy;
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
        .x = rand_f32(&rng, 0, 1024),
        .y = rand_f32(&rng, 0, 1024),
    };
    return pts->point + pts->point_count - 1;
}

static void print_point(Point *p) {
    printf("%.*s is at %.1f,%.1f\n", p->name.len, p->name.data, p->x, p->y);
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

    for (;;) {
        f64 energy = 0;
        for (u32 i = 0; i < pts.point_count; ++i) {
            Point *p = pts.point + i;
            if(!p->n) continue;

            f64 len2 = p->dx * p->dx + p->dy * p->dy;
            energy += len2;
            f64 len = sqrt(len2);
            if (len <= 0) len = 1;
            if (len < 100) len = 1;
            p->x += 0.001 * p->dx / p->n;
            p->y += 0.001 * p->dy / p->n;
            p->n = 0;
            p->dx = 0;
            p->dy = 0;
        }

        Point *p = point_get(&pts, str_from("SHOVEL"));
        printf("E: %f S=%.0f,%.0f\n", sqrt(energy), p->x, p->y);

        // bool done = 1;
        for (u32 i = 0; i < prg.instr_count; ++i) {
            Instr *instr = prg.instr + i;
            if (instr->type == INSTR_None) continue;
            // print_instr(instr, i);

            if (instr->type == INSTR_AT) {
                Point *p = point_get(&pts, instr->name);
                p->n++;
                p->dx += (instr->x - p->x);
                p->dy += (instr->y - p->y);
            } else if (instr->type == INSTR_BETWEEN) {
                Point *pa = point_get(&pts, instr->a);
                Point *pb = point_get(&pts, instr->name);
                Point *pc = point_get(&pts, instr->b);

                i64 xa = pa->x;
                i64 ya = pa->y;
                i64 xb = pb->x;
                i64 yb = pb->y;
                i64 xc = pc->x;
                i64 yc = pc->y;

                // A -- B -- C
                i64 new_xb = (xa + xc) / 2;
                i64 new_yb = (ya + yc) / 2;
                   
                i64 new_xa = xb + (xb - xc) * 2;
                i64 new_ya = yb + (yb - yc) * 2;

                i64 new_xc = xb + (xb - xa) * 2;
                i64 new_yc = yb + (yb - ya) * 2;

                pa->n++;
                pb->n++;
                pc->n++;
                pa->dx += (new_xa - pa->x) * 0.3;
                pa->dy += (new_ya - pa->y) * 0.3;
                pb->dx += (new_xb - pb->x) * 0.3;
                pb->dy += (new_yb - pb->y) * 0.3;
                pc->dx += (new_xc - pc->x) * 0.3;
                pc->dy += (new_yc - pc->y) * 0.3;
            } else if (instr->type == INSTR_REL) {
                Point *pa = point_get(&pts, instr->name);
                Point *pb = point_get(&pts, instr->a);
                i64 xa = pa->x;
                i64 ya = pa->y;
                i64 xb = pb->x;
                i64 yb = pb->y;

                i64 new_xa = xb - instr->x;
                i64 new_ya = yb - instr->y;
                i64 new_xb = xa + instr->x;
                i64 new_yb = ya + instr->y;
                   
                pa->n++;
                pb->n++;
                pa->dx += new_xa - pa->x;
                pa->dy += new_ya - pa->y;
                pb->dx += new_xb - pb->x;
                pb->dy += new_yb - pb->y;
            }
        }

        // print_point(p);

        // if (0) {
        //     printf("==== DONE ====\n");

        //     for (u32 i = 0; i < pts.point_count; ++i) {
        //         Point *p = pts.point + i;
        //         // if(p->has_coords) printf("%.*s,%ld,%ld\n", p->name.len, p->name.data, p->x, p->y);
        //     }
        //     // print_point(x);
        //     print_point(p);
        //     break;
        // }
    }
}

static void day07(void) {
    day07_part1("input/day07.txt");
}
