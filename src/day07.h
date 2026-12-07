#pragma once
#include "parse.h"
#include "rand.h"

#define MAX_RULES 1024
#define MAX_POINTS 1024
typedef struct {
    u32 index;
    String name;
} Point;

typedef struct {
    // A B ...
    f64 values[MAX_POINTS];

    // X Y
    f64 pos[2];
} Row;

typedef struct {
    // point[row][col]

    // X Y A B C .....
    u32 row_count;
    Row rows[MAX_RULES];

    u32 point_count;
    Point points[MAX_POINTS];
} Matrix;

static Point *mtx_get_point(Matrix *mtx, String name) {
    for (u32 i = 0; i < mtx->point_count; ++i) {
        Point *point = mtx->points + i;
        if (str_eq(point->name, name)) return point;
    }

    assert(mtx->point_count < array_count(mtx->points));
    u32 ix = mtx->point_count++;
    mtx->points[ix] = (Point){.name = name, .index = ix};
    return mtx->points + ix;
}

static Row *mtx_add_row(Matrix *mtx) {
    assert(mtx->row_count < array_count(mtx->rows));
    return mtx->rows + mtx->row_count++;
}

static void mtx_add_at(Matrix *mtx, String name, f64 x, f64 y) {
    Point *p = mtx_get_point(mtx, name);
    Row *row = mtx_add_row(mtx);
    row->pos[0] = x;
    row->pos[1] = y;
    row->values[p->index] = 1.0;
}

// P          = (A + B)/2
// A + B - 2P = 0
static void mtx_add_between(Matrix *mtx, String name, String a, String b) {
    Point *p = mtx_get_point(mtx, name);
    Point *pa = mtx_get_point(mtx, a);
    Point *pb = mtx_get_point(mtx, b);
    Row *row = mtx_add_row(mtx);
    row->values[p->index] = -2.0;
    row->values[pa->index] = 1.0;
    row->values[pb->index] = 1.0;
}

// P     = F + dir
// P - F = dir
static void mtx_add_rel(Matrix *mtx, String name, f64 dx, f64 dy, String from) {
    Point *p = mtx_get_point(mtx, name);
    Point *f = mtx_get_point(mtx, from);
    Row *row = mtx_add_row(mtx);
    row->pos[0] = dx;
    row->pos[1] = dy;
    row->values[p->index] = 1.0;
    row->values[f->index] = -1.0;
}

static f64 flt_simplify(f64 f) {
    if (f > 1e-8) return f;
    if (f < -1e-8) return f;
    return 0;
}

// dst += src*a
static void mtx_rowop(Matrix *mtx, Row *dst, Row *src, f64 factor) {
    for (u32 i = 0; i < mtx->point_count; ++i) {
        dst->values[i] += src->values[i] * factor;
        dst->values[i] = flt_simplify(dst->values[i]);
    }
    for (u32 i = 0; i < 2; ++i) {
        dst->pos[i] += src->pos[i] * factor;
        dst->pos[i] = flt_simplify(dst->pos[i]);
    }
}

// dst *= a
static void mtx_rowmul(Matrix *mtx, Row *dst, f64 factor) {
    for (u32 i = 0; i < mtx->point_count; ++i) {
        dst->values[i] *= factor;
        dst->values[i] = flt_simplify(dst->values[i]);
    }
    for (u32 i = 0; i < 2; ++i) {
        dst->pos[i] *= factor;
        dst->pos[i] = flt_simplify(dst->pos[i]);
    }
}

static void mtx_print(Matrix *mtx) {
    printf("=======================\n");
    for (u32 i = 0; i < mtx->row_count; ++i) {
        Row *row = mtx->rows + i;

        String name = i < mtx->point_count ? mtx->points[i].name : str_from("");
        printf("%*.*s ", 10, name.len, name.data);

        for (u32 j = 0; j < 2; ++j) {
            printf("%8.0f ", row->pos[j]);
        }
        printf("| ");
        for (u32 j = 0; j < mtx->point_count; ++j) {
            if (row->values[j] == 0)
                printf(" ");
            else if (row->values[j] == 1)
                printf("1");
            else
                printf("x");
        }
        printf("\n");
    }
}

static Row *mtx_find_row_with_nonzero(Matrix *mtx, u32 row_start, u32 col) {
    for (u32 i = row_start; i < mtx->row_count; ++i) {
        Row *row = mtx->rows + i;
        if (row->values[col] != 0) return row;
    }
    return 0;
}

static void mtx_solve(Matrix *mtx) {
    // find row that has a 1 at col 0
    u32 row_ix = 0;
    for (u32 col_ix = 0; col_ix < mtx->point_count; ++col_ix) {
        // printf("COL=%d ROW=%d\n", col_ix, row_ix);
        if (row_ix >= mtx->row_count) break;

        Row *row = mtx->rows + row_ix;

        // Make sure this col is nonzero
        if (row->values[col_ix] == 0) {
            Row *row2 = mtx_find_row_with_nonzero(mtx, row_ix + 1, col_ix);
            if (!row2) continue;
            mtx_rowop(mtx, row, row2, 1);
        }
        // mtx_print(mtx);
        mtx_rowmul(mtx, row, 1.0 / row->values[col_ix]);
        // mtx_print(mtx);

        // Make rest below zero at col
        for (u32 j = 0; j < mtx->row_count; ++j) {
            if (j == row_ix) continue;
            Row *row2 = mtx->rows + j;
            if (!row2->values[col_ix]) continue;
            mtx_rowop(mtx, row2, row, -row2->values[col_ix]);
        }

        row_ix++;
        // mtx_print(mtx);
    }
}

static Matrix mtx;

static void day07_part1(char *path) {
    char *file = fs_readfile(path);
    Parse p = {file};

    while (parse_peek(&p)) {
        String name = parse_word(&p);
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
            mtx_add_at(&mtx, name, x, y);
        } else if (next == 'b') {
            parse_label(&p, "between");
            parse_whitespace(&p);
            String a = parse_word(&p);
            parse_whitespace(&p);
            parse_label(&p, "and");
            parse_whitespace(&p);
            String b = parse_word(&p);
            mtx_add_between(&mtx, name, a, b);
        } else {
            i64 dx = parse_i64(&p);
            assert(parse_next(&p) == ',');
            i64 dy = parse_i64(&p);
            parse_whitespace(&p);
            parse_label(&p, "from");
            parse_whitespace(&p);
            String from = parse_word(&p);
            mtx_add_rel(&mtx, name, dx, dy, from);
        }
        parse_whitespace(&p);
    }

    // Solve the equations
    // mtx_print(&mtx);
    mtx_solve(&mtx);
    // mtx_print(&mtx);

    // Solutions
    Point *p_shovel = mtx_get_point(&mtx, str_from("SHOVEL"));
    Point *p_x = mtx_get_point(&mtx, str_from("X"));

    i64 part1_x = 0;
    i64 part1_y = 0;
    i64 part2_x = 0;
    i64 part2_y = 0;
    for (u32 i = 0; i < mtx.row_count; ++i) {
        Row *row = mtx.rows + i;
        if (row->values[p_shovel->index] != 0) {
            part1_x = row->pos[0] + 0.5f;
            part1_y = row->pos[1] + 0.5f;
        }
        if (row->values[p_x->index] != 0) {
            part2_x = row->pos[0] + 0.5f;
            part2_y = row->pos[1] + 0.5f;
        }
    }
    printf("Day7 Part1: %ld,%ld\n", part1_x, part1_y);
    assert(part1_x == 15794);
    assert(part1_y == 14080);

    printf("Day7 Part2: %ld,%ld\n", part2_x, part2_y);
    assert(part2_x == 11968);
    assert(part2_y == 14206);
}

static void day07(void) {
    // day07_part1("input/day07_example.txt");
    day07_part1("input/day07.txt");
}
