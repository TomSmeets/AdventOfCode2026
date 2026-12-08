// Copyright (c) 2026 - Tom Smeets <tom@tsmeets.nl>
// day06.h - Advent Of Code day 6
#pragma once
// 1. make graph
// 2. keep "Melting" items with least connections
// 3. Last item is the center

#include "parse.h"

typedef struct Node Node;
struct Node {
    u32 id;

    // Node exists
    bool valid;

    // Refer to node id's
    u32 edge_count;
    Node *edge_list[4];

    // Calculated coordinates
    bool has_coords;
    int x;
    int y;
};

typedef struct {
    u32 node_count;
    Node node_list[1024 * 2];
} Graph;

static void graph_add_directed(Graph *g, u32 a, u32 b) {
    if (g->node_count <= a) g->node_count = a + 1;

    Node *n = g->node_list + a;
    assert(n->edge_count < array_count(n->edge_list));
    n->id = a;
    n->valid = true;
    n->edge_list[n->edge_count++] = &g->node_list[b];
}

static void graph_add(Graph *g, u32 a, u32 b) {
    graph_add_directed(g, a, b);
    graph_add_directed(g, b, a);
}

static void parse_graph(Parse *p, Graph *g) {
    for (;;) {
        parse_whitespace(p);
        if (parse_peek(p) == 0) break;
        u32 a = parse_num(p);
        parse_label(p, "-");

        for (;;) {
            u32 b = parse_num(p);
            graph_add(g, a, b);
            if (parse_peek(p) != ',') break;
            parse_next(p);
        }
    }
}

static void print_graph(Graph *g) {
    printf("Nodes:\n");
    for (u32 i = 0; i < g->node_count; ++i) {
        Node *n = g->node_list + i;
        if (!n->valid) continue;
        printf("Node[%u] = e=%u x=%i y=%i\n", i, n->edge_count, n->x, n->y);
    }
}

// static u32 day06_part1(char *input) {
//     Graph g = {};
//     Parse p = {input};
//     parse_graph(&p, &g);
//     u32 n = graph_find(&g);
//     return n;
// }

static void graph_set_coord(Graph *g, u32 node, int x, int y) {
    g->node_list[node].has_coords = 1;
    g->node_list[node].x = x;
    g->node_list[node].y = y;
}

static Node *graph_get(Graph *g, u32 node) {
    return g->node_list + node;
}

static void graph_set_coords(Graph *g) {
    Node *cursor = 0;
    for (u32 i = 0; i < g->node_count; ++i) {
        Node *n = g->node_list + i;
        if (!n->valid) continue;
        if (n->edge_count != 2) continue;
        cursor = n;
        break;
    }

    cursor->x = 1;
    cursor->y = 1;
    // printf("Corner[%u] = %u,%u\n", cursor->id, cursor->x, cursor->y);

    // Outer ring
    for (;;) {
        // Make first path along top edge
        Node *next = 0;
        for (u32 i = 0; i < cursor->edge_count; ++i) {
            Node *n = cursor->edge_list[i];
            if (n->edge_count >= 4) continue;
            if (n->has_coords) continue;
            next = n;
            break;
        }

        if (!next) break;
        next->has_coords = 1;
        next->x = cursor->x + 1;
        next->y = 1;
        cursor = next;

        // printf("Edge[%u] = %u,%u\n", cursor->id, cursor->x, cursor->y);

        // Found another corner
        if (cursor->edge_count == 2) break;
    }

    int above_y = 1;
    for (;;) {
        u32 found = 0;
        // Find nodes below 'above_y'
        for (u32 i = 0; i < g->node_count; ++i) {
            Node *node = g->node_list + i;
            if (node->has_coords) continue;

            // Find node above this node
            Node *above = 0;
            for (u32 i = 0; i < node->edge_count; ++i) {
                Node *e = node->edge_list[i];
                if (!e->has_coords) continue;
                if (e->y != above_y) continue;
                above = e;
                break;
            }

            if (!above) continue;
            node->has_coords = 1;
            node->x = above->x;
            node->y = above_y + 1;
            // printf("Node[%u] = %u,%u\n", node->id, node->x, node->y);
            found++;
        }
        if (found == 0) break;
        above_y++;
    }
}

static void graph_flipx(Graph *g) {
    for (u32 i = 0; i < g->node_count; ++i) {
        Node *node = g->node_list + i;
        node->x = -node->x;
    }
}

static void graph_flipy(Graph *g) {
    for (u32 i = 0; i < g->node_count; ++i) {
        Node *node = g->node_list + i;
        node->y = -node->y;
    }
}

static void graph_rotate(Graph *g) {
    for (u32 i = 0; i < g->node_count; ++i) {
        Node *node = g->node_list + i;
        int x2 = -node->y;
        int y2 = node->x;
        node->x = x2;
        node->y = y2;
    }
}

static void graph_offset(Graph *g, int dx, int dy) {
    for (u32 i = 0; i < g->node_count; ++i) {
        Node *node = g->node_list + i;
        node->x += dx;
        node->y += dy;
    }
}

static u32 day06_part1(char *input) {
    Graph g = {};
    Parse p = {input};
    parse_graph(&p, &g);
    graph_set_coords(&g);

    int max_x = 0;
    int max_y = 0;
    for (u32 i = 0; i < g.node_count; ++i) {
        Node *node = g.node_list + i;
        if (node->x > max_x) max_x = node->x;
        if (node->y > max_y) max_y = node->y;
    }

    int mid_x = (max_x - 1) / 2 + 1;
    int mid_y = (max_y - 1) / 2 + 1;
    for (u32 i = 0; i < g.node_count; ++i) {
        Node *node = g.node_list + i;
        if (node->x != mid_x) continue;
        if (node->y != mid_y) continue;
        // printf("Center = %u @ %u,%u\n", node->id, node->x, node->y);
        printf("Day6 Part1: %u\n", i);
        return i;
    }
    return 0;
}

static Node *day06_part2(char *input) {
    Graph g = {};
    Parse p = {input};
    parse_graph(&p, &g);
    graph_set_coords(&g);

    int x1 = 47;
    int y1 = 30;

    int x2 = 29;
    int y2 = 59;

    int x3 = 56;
    int y3 = 35;

    // flips
    for (u32 i = 0; i < 2; ++i) {
        // rotations
        for (u32 j = 0; j < 4; ++j) {
            Node *n1 = &g.node_list[1];
            Node *n2 = &g.node_list[2];
            Node *n3 = &g.node_list[3];

            // Offset
            graph_offset(&g, x1 - n1->x, y1 - n1->y);
            bool n1_ok = n1->x == x1 && n1->y == y1;
            bool n2_ok = n2->x == x2 && n2->y == y2;
            bool n3_ok = n3->x == x3 && n3->y == y3;
            // printf("Node[%u] = %u,%u \n", n1->id, n1->x, n1->y);
            // printf("Node[%u] = %u,%u \n", n2->id, n2->x, n2->y);
            // printf("Node[%u] = %u,%u \n", n3->id, n3->x, n3->y);
            if (n1_ok && n2_ok && n3_ok) {
                Node *node = &g.node_list[2026];
                // printf("Node[%u] = %u,%u\n", node->id, node->x, node->y);
                printf("Day6 Part2: %u,%u\n", node->x, node->y);
                return node;
            }

            // printf("ROTATE\n");
            graph_rotate(&g);
        }
        // printf("FLIP\n");
        graph_flipx(&g);
    }
    return 0;
}

static void day06(void) {
    char *input = fs_readfile("input/day06.txt");
    assert(day06_part1(input) == 1313);

    Node *ans2 = day06_part2(input);
    assert(ans2->x == 46 && ans2->y == 56);
}
