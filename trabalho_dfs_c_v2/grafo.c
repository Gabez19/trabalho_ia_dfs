#include "grafo.h"
#include <stdlib.h>

static NoAdj* no_criar(int v) {
    NoAdj* no = (NoAdj*)malloc(sizeof(NoAdj));
    if (!no) return NULL;
    no->v = v;
    no->prox = NULL;
    return no;
}

Grafo* grafo_criar(int n) {
    Grafo* g = (Grafo*)malloc(sizeof(Grafo));
    if (!g) return NULL;
    g->n = n;
    g->adj = (NoAdj**)calloc(n, sizeof(NoAdj*));
    if (!g->adj) { free(g); return NULL; }
    return g;
}

void grafo_inserir_aresta(Grafo* g, int u, int v, bool undirected) {
    if (!g) return;
    if (u < 0 || v < 0 || u >= g->n || v >= g->n) return;
    NoAdj* a = no_criar(v);
    if (!a) return;
    a->prox = g->adj[u];
    g->adj[u] = a;
    if (undirected) {
        NoAdj* b = no_criar(u);
        if (!b) return;
        b->prox = g->adj[v];
        g->adj[v] = b;
    }
}

void grafo_destruir(Grafo* g) {
    if (!g) return;
    for (int i = 0; i < g->n; i++) {
        NoAdj* p = g->adj[i];
        while (p) {
            NoAdj* t = p->prox;
            free(p);
            p = t;
        }
    }
    free(g->adj);
    free(g);
}
