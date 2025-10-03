#include "dfs.h"
#include <stdlib.h>

Pilha* pilha_criar(void) {
    Pilha* p = (Pilha*)malloc(sizeof(Pilha));
    if (!p) return NULL;
    p->topo = NULL;
    return p;
}
void pilha_push(Pilha* p, int v) {
    PilhaNo* no = (PilhaNo*)malloc(sizeof(PilhaNo));
    if (!no) return;
    no->v = v;
    no->prox = p->topo;
    p->topo = no;
}
bool pilha_vazia(Pilha* p) { return p->topo == NULL; }
int pilha_pop(Pilha* p) {
    PilhaNo* no = p->topo;
    int v = no->v;
    p->topo = no->prox;
    free(no);
    return v;
}
void pilha_destruir(Pilha* p) {
    if (!p) return;
    while (!pilha_vazia(p)) pilha_pop(p);
    free(p);
}

static bool dfs_rec_aux(const Grafo* g, int u, int t, int* pai, int* ordem, int* k, int* visitado, long* exp, long* ar) {
    visitado[u] = 1;
    ordem[(*k)++] = u;
    (*exp)++;
    if (u == t) return true;
    for (NoAdj* p = g->adj[u]; p; p = p->prox) {
        (*ar)++;
        int v = p->v;
        if (!visitado[v]) {
            pai[v] = u;
            if (dfs_rec_aux(g, v, t, pai, ordem, k, visitado, exp, ar)) return true;
        }
    }
    return false;
}

bool dfs_rec(const Grafo* g, int s, int t, int* pai, int* ordem, int* k, int* visitado, long* exp, long* ar) {
    for (int i = 0; i < g->n; i++) { pai[i] = -1; visitado[i] = 0; }
    *k = 0; *exp = 0; *ar = 0;
    return dfs_rec_aux(g, s, t, pai, ordem, k, visitado, exp, ar);
}

bool dfs_iter(const Grafo* g, int s, int t, int* pai, int* ordem, int* k, long* exp, long* ar) {
    int* visitado = (int*)calloc(g->n, sizeof(int));
    if (!visitado) return false;
    for (int i = 0; i < g->n; i++) pai[i] = -1;
    *k = 0; *exp = 0; *ar = 0;

    Pilha* p = pilha_criar();
    if (!p) { free(visitado); return false; }
    pilha_push(p, s);

    while (!pilha_vazia(p)) {
        int u = pilha_pop(p);
        if (!visitado[u]) {
            visitado[u] = 1;
            ordem[(*k)++] = u;
            (*exp)++;
            if (u == t) { pilha_destruir(p); free(visitado); return true; }
            for (NoAdj* q = g->adj[u]; q; q = q->prox) {
                (*ar)++;
                int v = q->v;
                if (!visitado[v]) { pai[v] = u; pilha_push(p, v); }
            }
        }
    }
    pilha_destruir(p);
    free(visitado);
    return false;
}
