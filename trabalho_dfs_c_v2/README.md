
Trabalho prático de IA
Busca em Profundidade em C com estruturas dinâmicas

Como compilar
gcc -std=c11 -O2 -Wall -Wextra -pedantic main.c grafo.c dfs.c -o dfs
Opcional usar C99
gcc -std=c99 -O2 -Wall -Wextra -pedantic main.c grafo.c dfs.c -o dfs

Formato de entrada
Primeira linha n m
Segunda linha s t
Depois m linhas com arestas dirigidas u v

Como executar com um caso
./dfs < casos/caso1.txt

Casos incluídos
caso1.txt grafo acíclico curto com caminho
caso2.txt grafo com ciclo
caso3.txt grafo desconexo sem caminho

Saídas esperadas
Será impressa a ordem de visita e o caminho reconstruído tanto para DFS recursivo quanto para o iterativo


Uso com grafo não direcionado
Adicionar a opção --undirected na linha de comando
Exemplo de execução
./dfs --undirected < casos/caso1.txt

Compilação com Make
make
make clean
