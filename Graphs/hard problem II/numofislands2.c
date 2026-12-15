#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *parent;
    int *size;
} DisjointSet;

// Initialize DSU
void init(DisjointSet *ds, int n) {
    ds->parent = (int *)malloc(n * sizeof(int));
    ds->size = (int *)malloc(n * sizeof(int));

    for (int i = 0; i < n; i++) {
        ds->parent[i] = i;
        ds->size[i] = 1;
    }
}

// Find with path compression
int findParent(DisjointSet *ds, int u) {
    if (ds->parent[u] == u)
        return u;

    return ds->parent[u] =
           findParent(ds, ds->parent[u]);
}

// Union by size
int unionBySize(DisjointSet *ds, int u, int v) {
    int pu = findParent(ds, u);
    int pv = findParent(ds, v);

    if (pu == pv)
        return 0;

    if (ds->size[pu] < ds->size[pv]) {
        ds->parent[pu] = pv;
        ds->size[pv] += ds->size[pu];
    }
    else {
        ds->parent[pv] = pu;
        ds->size[pu] += ds->size[pv];
    }

    return 1;
}

// Number of Islands II
int* numOfIslands(int n, int m, int A[][2], int k) {

    int total = n * m;

    int *visited = (int *)calloc(total, sizeof(int));
    int *answer = (int *)malloc(k * sizeof(int));

    DisjointSet ds;
    init(&ds, total);

    int islands = 0;

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    for (int i = 0; i < k; i++) {

        int r = A[i][0];
        int c = A[i][1];

        int cell = r * m + c;

        // Check duplicate operation
        if (visited[cell]) {
            answer[i] = islands;
            continue;
        }

        // Convert water into land
        visited[cell] = 1;
        islands++;

        // Check four directions
        for (int d = 0; d < 4; d++) {

            int nr = r + dr[d];
            int nc = c + dc[d];

            // Check matrix boundaries
            if (nr >= 0 && nr < n &&
                nc >= 0 && nc < m) {

                int neighbour = nr * m + nc;

                // Merge adjacent islands
                if (visited[neighbour]) {
                    if (unionBySize(&ds, cell, neighbour)) {
                        islands--;
                    }
                }
            }
        }

        answer[i] = islands;
    }

    free(visited);
    free(ds.parent);
    free(ds.size);

    return answer;
}

int main() {

    int n = 4, m = 5;
    int k = 4;

    int A[][2] = {
        {1, 1},
        {0, 1},
        {3, 3},
        {3, 4}
    };

    int *result = numOfIslands(n, m, A, k);

    printf("Number of islands after each operation:\n");

    for (int i = 0; i < k; i++) {
        printf("%d ", result[i]);
    }

    printf("\n");

    free(result);

    return 0;
}