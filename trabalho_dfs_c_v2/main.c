#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "grafo.h"
#include "dfs.h"

static void imprime_ordem(const char* titulo, int* ordem, int k) {
    printf("%s ", titulo);
    for (int i = 0; i < k; i++) {
        if (i) printf(" ");
        printf("%d", ordem[i]);
    }
    printf("\n");
}

static void imprime_caminho(const char* titulo, int* pai, int s, int t) {
    if (s == t) { printf("%s %d\n", titulo, s); return; }
    int cap = 1024;
    int* tmp = (int*)malloc(cap * sizeof(int));
    int k = 0;
    for (int v = t; v != -1; v = pai[v]) {
        if (k == cap) { cap *= 2; tmp = (int*)realloc(tmp, cap * sizeof(int)); }
        tmp[k++] = v;
        if (v == s) break;
    }
    if (tmp[k - 1] != s) { printf("%s inexistente\n", titulo); free(tmp); return; }
    printf("%s ", titulo);
    for (int i = k - 1; i >= 0; i--) {
        if (i != k - 1) printf(" ");
        printf("%d", tmp[i]);
    }
    printf("\n");
    free(tmp);
}

int main(int argc, char** argv) {
    bool undirected = false;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--undirected") == 0) undirected = true;
    }

    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 1;
    int s, t;
    if (scanf("%d %d", &s, &t) != 2) return 1;
    Grafo* g = grafo_criar(n);
    if (!g) return 1;

    for (int i = 0; i < m; i++) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) return 1;
        grafo_inserir_aresta(g, u, v, undirected);
    }

    int* pai = (int*)malloc(n * sizeof(int));
    int* ordem = (int*)malloc(n * sizeof(int));
    int* visitado = (int*)malloc(n * sizeof(int));
    if (!pai || !ordem || !visitado) return 1;
    int k = 0;
    long exp = 0, ar = 0;

    bool achou = dfs_rec(g, s, t, pai, ordem, &k, visitado, &exp, &ar);
    imprime_ordem("DFS recursivo, ordem de visita:", ordem, k);
    imprime_caminho("DFS recursivo, caminho:", pai, s, t);
    printf("expansoes=%ld arestas_exploradas=%ld\n", exp, ar);

    k = 0; exp = 0; ar = 0;
    achou = dfs_iter(g, s, t, pai, ordem, &k, &exp, &ar);
    imprime_ordem("DFS iterativo, ordem de visita:", ordem, k);
    imprime_caminho("DFS iterativo, caminho:", pai, s, t);
    printf("expansoes=%ld arestas_exploradas=%ld\n", exp, ar);

    free(pai); free(ordem); free(visitado);
    grafo_destruir(g);
    return 0;
}
