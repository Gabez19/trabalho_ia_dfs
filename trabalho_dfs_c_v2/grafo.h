#ifndef GRAFO_H
#define GRAFO_H
#include <stdbool.h>

typedef struct NoAdj {
    int v;
    struct NoAdj* prox;
} NoAdj;

typedef struct {
    int n;
    NoAdj** adj;
} Grafo;

Grafo* grafo_criar(int n);
void grafo_inserir_aresta(Grafo* g, int u, int v, bool undirected);
void grafo_destruir(Grafo* g);

#endif
