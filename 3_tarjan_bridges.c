// 3_tarjan_bridges.c

#include <stdio.h>
#include <stdlib.h>

#define MAX 100

int time = 0;

void dfs(int u, int parent, int visited[], int disc[], int low[],
         int graph[MAX][MAX], int V) {

    visited[u] = 1;
    disc[u] = low[u] = ++time;

    for (int v = 0; v < V; v++) {
        if (graph[u][v]) {

            if (!visited[v]) {
                dfs(v, u, visited, disc, low, graph, V);
                low[u] = low[u] < low[v] ? low[u] : low[v];

                if (low[v] > disc[u])
                    printf("Bridge: %d - %d\n", u, v);
            }
            else if (v != parent) {
                low[u] = low[u] < disc[v] ? low[u] : disc[v];
            }
        }
    }
}

void findBridges(int graph[MAX][MAX], int V) {
    int visited[MAX] = {0};
    int disc[MAX], low[MAX];

    for (int i = 0; i < V; i++)
        if (!visited[i])
            dfs(i, -1, visited, disc, low, graph, V);
}

int main() {
    int V = 5;
    int graph[MAX][MAX] = {0};

    graph[0][1] = graph[1][0] = 1;
    graph[1][2] = graph[2][1] = 1;
    graph[2][0] = graph[0][2] = 1;
    graph[1][3] = graph[3][1] = 1;
    graph[3][4] = graph[4][3] = 1;

    findBridges(graph, V);
    return 0;
}