// Copyright (c) 2026 - Tom Smeets <tom@tsmeets.nl>
// day07.h - Advent Of Code day 7
#pragma once
#include "parse.h"
#include "rand.h"

#define MAX_RULES 1024
#define MAX_POINTS 1024
typedef struct {
    u32 index;
    String name;
} Point;

// Single matrix row
// nA + mB + ... = oX + pY
typedef struct {
    // A B ...
    f64 values[MAX_POINTS];

    // X Y
    f64 pos[2];
} Row;

// Each row is an equation
// [0]  A          = 1X + 3Y (A at 1,3)
// [1]  A - 2B + C = 0       (B between A and C) (A + C = 2B)
// [2] -A      + C = 4X      (C 4,0 from A)      (C = A + 4X)
//
// These can be solved by performing row operations
//
// First Column
// [1] -= [0]
// [2] += [0]
//
// Results in:
// [0]  A          =  1X + 3Y
// [1]    - 2B + C = -1X - 3Y
// [2]           C =  5X + 3Y
//
// Second Column
// [1] /= -2
//
// Results in:
// [0]  A            =     1X +     3Y
// [1]    B - (1/2)C = (1/2)X + (3/2)Y
// [2]             C =     5X +     3Y
//
// Third Column
// [1] += (1/2)*[2]
//
// Results in:
// [0]  A     = 1X + 3Y
// [1]    B   = 3X + 3Y
// [2]      C = 5X + 3Y
typedef struct {
    // Matrix rows
    // - every rule becomes a row (initially)
    // - every point becomes a column
    u32 row_count;
    Row rows[MAX_RULES];

    // Name -> Column index mapping
    u32 point_count;
    Point points[MAX_POINTS];
} Matrix;

// Get a point by name, or create one if it is new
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

// Add a new row to the matrix, to be filled later
static Row *mtx_add_row(Matrix *mtx) {
    assert(mtx->row_count < array_count(mtx->rows));
    return mtx->rows + mtx->row_count++;
}

// Create a 'name AT x,y' rule as a row in the matrix
static void mtx_add_at(Matrix *mtx, String name, f64 x, f64 y) {
    Point *p = mtx_get_point(mtx, name);
    Row *row = mtx_add_row(mtx);
    row->pos[0] = x;
    row->pos[1] = y;
    row->values[p->index] = 1.0;
}

// Create a 'name BETWEEN a AND b' rule as a row in the matrix
static void mtx_add_between(Matrix *mtx, String name, String a, String b) {
    Point *p = mtx_get_point(mtx, name);
    Point *pa = mtx_get_point(mtx, a);
    Point *pb = mtx_get_point(mtx, b);
    Row *row = mtx_add_row(mtx);

    //          P = (A + B)/2
    //         2P =  A + B
    // A + B - 2P = 0
    row->values[p->index] = -2.0;
    row->values[pa->index] = 1.0;
    row->values[pb->index] = 1.0;
}

// Create a 'name dx,dy FROM from' rule as a row in the matrix
static void mtx_add_rel(Matrix *mtx, String name, f64 dx, f64 dy, String from) {
    Point *p = mtx_get_point(mtx, name);
    Point *f = mtx_get_point(mtx, from);
    Row *row = mtx_add_row(mtx);

    // P     = F + X + Y
    // P - F =     X + Y
    row->values[p->index] = 1.0;
    row->values[f->index] = -1.0;
    row->pos[0] = dx;
    row->pos[1] = dy;
}

// Clamp floats close to zero to zero
static f64 flt_simplify(f64 f) {
    if (f > 1e-8) return f;
    if (f < -1e-8) return f;
    return 0;
}

// Matrix row operation
// > dst += src*a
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

// Matrix row operation
// > dst *= a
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

// Pretty print the matrix
// 0 -> whitespace
// 1 -> 1
// x -> 'x'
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

// Find a row in this matrix that contains a non-zero value at the current col
// consider only rows starting from 'row_start'
static Row *mtx_find_row_with_nonzero(Matrix *mtx, u32 row_start, u32 col) {
    for (u32 i = row_start; i < mtx->row_count; ++i) {
        Row *row = mtx->rows + i;
        if (row->values[col] != 0) return row;
    }
    return 0;
}

static void mtx_solve(Matrix *mtx) {
    // Iterate over all columns in turn.
    //  1. Scale one row so it contains a '1' at this column.
    //  2. Add a scaled version to all other rows so they contain a '0' at this column.
    //  3. Continue to the next column
    u32 row_ix = 0;
    for (u32 col_ix = 0; col_ix < mtx->point_count; ++col_ix) {
        if (row_ix >= mtx->row_count) break;
        Row *row = mtx->rows + row_ix;

        // Make sure this col is nonzero
        // We can just add another row to make it nonzero
        if (row->values[col_ix] == 0) {
            Row *row2 = mtx_find_row_with_nonzero(mtx, row_ix + 1, col_ix);

            // If there is no row with a non-zero value in this column
            // then there is no way to solve this point, so we skip it
            if (!row2) continue;

            // Just add it to our row, so it becomes non-zero
            mtx_rowop(mtx, row, row2, 1);
        }

        // Step 1: Scale the row so it starts with a '1'
        mtx_rowmul(mtx, row, 1.0 / row->values[col_ix]);

        // Step 2: Add it to the other rows so that they become '0' here
        for (u32 j = 0; j < mtx->row_count; ++j) {
            if (j == row_ix) continue; // (don't clear our own row)

            // our row is 1
            Row *row2 = mtx->rows + j;

            // Check if already zero
            if (!row2->values[col_ix]) continue;

            // r1:  A ... = ...
            // r2: xA ... = ...
            //
            // Apply: r2 - r1*x
            // r2: 0A ... = ...
            mtx_rowop(mtx, row2, row, -row2->values[col_ix]);
        }

        // Continue to the next row
        row_ix++;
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
    day07_part1("input/day07.txt");
}
