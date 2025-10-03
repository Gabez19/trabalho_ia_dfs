#ifndef DFS_H
#define DFS_H
#include "grafo.h"
#include <stdbool.h>

typedef struct PilhaNo {
    int v;
    struct PilhaNo* prox;
} PilhaNo;

typedef struct {
    PilhaNo* topo;
} Pilha;

Pilha* pilha_criar(void);
void pilha_push(Pilha* p, int v);
bool pilha_vazia(Pilha* p);
int  pilha_pop(Pilha* p);
void pilha_destruir(Pilha* p);

bool dfs_rec(const Grafo* g, int s, int t, int* pai, int* ordem, int* k, int* visitado, long* exp, long* ar);
bool dfs_iter(const Grafo* g, int s, int t, int* pai, int* ordem, int* k, long* exp, long* ar);

#endif
