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
void unionBySize(DisjointSet *ds, int u, int v) {
    int pu = findParent(ds, u);
    int pv = findParent(ds, v);

    if (pu == pv)
        return;

    if (ds->size[pu] < ds->size[pv]) {
        ds->parent[pu] = pv;
        ds->size[pv] += ds->size[pu];
    }
    else {
        ds->parent[pv] = pu;
        ds->size[pu] += ds->size[pv];
    }
}

// Find largest island after changing at most one zero
int largestIsland(int n, int grid[n][n]) {

    int total = n * n;

    DisjointSet ds;
    init(&ds, total);

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    // Step 1: Build connected components
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {

            if (grid[r][c] == 0)
                continue;

            int cell = r * n + c;

            for (int d = 0; d < 4; d++) {

                int nr = r + dr[d];
                int nc = c + dc[d];

                if (nr >= 0 && nr < n &&
                    nc >= 0 && nc < n &&
                    grid[nr][nc] == 1) {

                    int neighbour = nr * n + nc;

                    unionBySize(&ds, cell, neighbour);
                }
            }
        }
    }

    int maxIsland = 0;

    // Step 2: Find largest existing island
    for (int i = 0; i < total; i++) {
        if (ds.parent[i] == i &&
            ds.size[i] > maxIsland) {
            maxIsland = ds.size[i];
        }
    }

    // Step 3: Try changing each zero into one
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {

            if (grid[r][c] == 1)
                continue;

            int uniqueParents[4];
            int count = 0;
            int currentSize = 1;

            for (int d = 0; d < 4; d++) {

                int nr = r + dr[d];
                int nc = c + dc[d];

                if (nr >= 0 && nr < n &&
                    nc >= 0 && nc < n &&
                    grid[nr][nc] == 1) {

                    int parent = findParent(
                        &ds, nr * n + nc
                    );

                    // Avoid duplicate components
                    int found = 0;

                    for (int j = 0; j < count; j++) {
                        if (uniqueParents[j] == parent) {
                            found = 1;
                            break;
                        }
                    }

                    if (!found) {
                        uniqueParents[count++] = parent;
                        currentSize += ds.size[parent];
                    }
                }
            }

            if (currentSize > maxIsland)
                maxIsland = currentSize;
        }
    }

    free(ds.parent);
    free(ds.size);

    return maxIsland;
}

int main() {

    int n = 3;

    int grid[3][3] = {
        {1, 0, 1},
        {0, 1, 0},
        {1, 0, 1}
    };

    printf("Largest island size: %d\n",
           largestIsland(n, grid));

    return 0;
}