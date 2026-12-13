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

// Find minimum operations to connect graph
int makeConnected(int n, int edges[][2], int m) {

    if (m < n - 1)
        return -1;

    DisjointSet ds;
    init(&ds, n);

    for (int i = 0; i < m; i++) {
        unionBySize(&ds, edges[i][0], edges[i][1]);
    }

    int components = 0;

    for (int i = 0; i < n; i++) {
        if (findParent(&ds, i) == i)
            components++;
    }

    free(ds.parent);
    free(ds.size);

    return components - 1;
}

int main() {

    int n = 4;
    int m = 3;

    int edges[][2] = {
        {0, 1},
        {0, 2},
        {1, 2}
    };

    printf("Minimum operations required: %d\n",
           makeConnected(n, edges, m));

    return 0;
}