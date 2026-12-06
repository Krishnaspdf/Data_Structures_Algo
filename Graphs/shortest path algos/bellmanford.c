#include <stdio.h>

#define INF 1000000000

typedef struct {
    int u, v, wt;
} Edge;

void bellmanFord(int V, int E, Edge edges[],
                 int S, int dist[]) {

    // Initialize distances
    for (int i = 0; i < V; i++) {
        dist[i] = INF;
    }

    dist[S] = 0;

    // Relax all edges V-1 times
    for (int i = 0; i < V - 1; i++) {

        int updated = 0;

        for (int j = 0; j < E; j++) {

            int u = edges[j].u;
            int v = edges[j].v;
            int wt = edges[j].wt;

            if (dist[u] != INF &&
                dist[u] + wt < dist[v]) {

                dist[v] = dist[u] + wt;
                updated = 1;
            }
        }

        // Early termination if no distance changes
        if (!updated)
            break;
    }

    // Check for negative weight cycle
    for (int j = 0; j < E; j++) {

        int u = edges[j].u;
        int v = edges[j].v;
        int wt = edges[j].wt;

        if (dist[u] != INF &&
            dist[u] + wt < dist[v]) {

            dist[0] = -1;
            return;
        }
    }
}

int main() {

    int V, E, S;

    printf("Enter vertices and edges: ");
    scanf("%d %d", &V, &E);

    Edge edges[E];

    printf("Enter edges (u v weight):\n");

    for (int i = 0; i < E; i++) {
        scanf("%d %d %d",
              &edges[i].u,
              &edges[i].v,
              &edges[i].wt);
    }

    printf("Enter source vertex: ");
    scanf("%d", &S);

    int dist[V];

    bellmanFord(V, E, edges, S, dist);

    if (dist[0] == -1) {
        printf("-1\n");
    }
    else {
        printf("Shortest distances:\n");

        for (int i = 0; i < V; i++) {
            printf("%d ", dist[i]);
        }

        printf("\n");
    }

    return 0;
}