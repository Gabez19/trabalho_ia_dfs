CC=gcc
CFLAGS=-std=c11 -O2 -Wall -Wextra -pedantic
OBJS=main.o grafo.o dfs.o

all: dfs

dfs: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

main.o: main.c grafo.h dfs.h
grafo.o: grafo.c grafo.h
dfs.o: dfs.c dfs.h grafo.h

clean:
	rm -f $(OBJS) dfs

.PHONY: all clean
