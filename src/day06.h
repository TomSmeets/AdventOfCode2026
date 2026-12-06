#pragma once
// 1. make graph
// 2. keep "Melting" items with least connections
// 3. Last item is the center

#include "parse.h"
#define array_count(x) (sizeof(x) / sizeof((x)[0]))

typedef struct {
    bool valid;
    u32 edges;
} Node;

typedef struct {
    u32 a;
    u32 b;
} Edge;

typedef struct {
    u32 node_count;
    Node node_list[1024*64];
    
    u32 edge_count;
    Edge edge_list[1024*64];
} Graph;


static void graph_add(Graph *g, u32 a, u32 b) {
    if (a > b) return graph_add(g, b, a);
    printf("%u - %u\n", a, b);
    assert(a < array_count(g->node_list));
    assert(b < array_count(g->node_list));
    assert(g->edge_count < array_count(g->edge_list));

    // Find already connected
    for(u32 i = 0; i < g->edge_count; ++i) {
        if(g->edge_list[i].a == a && g->edge_list[i].b == b) {
            printf("SKIPPING\n");
            return;
        }
    }
    if (a >= g->node_count) g->node_count = a + 1;
    if (b >= g->node_count) g->node_count = b + 1;
    g->node_list[a].valid = 1;
    g->node_list[b].valid = 1;
    g->edge_list[g->edge_count++] = (Edge){a, b};
}

static u32 graph_count(Graph *g, u32 a) {
    u32 count = 0;
    for(u32 i = 0; i < g->edge_count; ++i) {
        if(g->edge_list[i].a == a || g->edge_list[i].b == a) {
            count++;
        }
    }
    return count;
}

static void graph_remove(Graph *g, u32 a) {
    for(u32 i = 0; i < g->edge_count; ++i) {
        Edge *e = g->edge_list + i;
        if(e->a == a || e->b == a) *e = (Edge){};
    }

    g->node_list[a].valid = 0;
    g->node_list[a].edges = 0;
}

static void graph_count_edges(Graph *g) {
    for(u32 i = 0; i < g->node_count; ++i) {
        Node *n = g->node_list + i;
        if(!n->valid) continue;
        n->edges = 0;
    }

    for(u32 i = 0; i < g->edge_count; ++i) {
        Edge *e = g->edge_list + i;
        g->node_list[e->a].edges++;
        g->node_list[e->b].edges++;
    }
}

static u32 graph_find(Graph *g) {
    for(;;) {
        // printf("=============\n");
        graph_count_edges(g);
        for(u32 i = 0; i < g->node_count; ++i) {
            Node *n = g->node_list + i;
            if(!n->valid) continue;
            // printf("%u: %u\n", i, n->edges);
            if (n->edges >= 4) continue;
            if (n->edges == 0) {
                printf("DONE: %u\n", i);
                return i;
            }
            graph_remove(g, i);
            // printf("REM: %u\n", i);
        }
    }
    return 0;
}

static void day06(void) {
    Parse p = {fs_readfile("input/day06.txt")};
    assert(!error);

    static Graph g = {};
    for(;;) {
        parse_whitespace(&p);
        if(parse_peek(&p) == 0) break;
        u32 a = parse_num(&p);
        parse_label(&p, "-");

        for(;;) {
            u32 b = parse_num(&p);
            graph_add(&g, a, b);
            if(parse_peek(&p) != ',') break;
            parse_next(&p);
        }
    }

    printf("Edges:\n");
    for(u32 i = 0; i < g.edge_count; ++i) {
        Edge *e = g.edge_list + i;
        printf("%u - %u\n", e->a, e->b);
    }

    graph_count_edges(&g);

    printf("Nodes:\n");
    for(u32 i = 0; i < g.node_count; ++i) {
        Node *n = g.node_list + i;
        if(!n->valid) continue;
        printf("Node[%u] = %u\n", i, n->edges);
    }
    graph_find(&g);
}
