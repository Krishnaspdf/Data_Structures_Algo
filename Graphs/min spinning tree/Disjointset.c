#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *parent;
    int *rank;
    int *size;
    int n;
} DisjointSet;

// Initialize Disjoint Set
void DisjointSetInit(DisjointSet *ds, int n) {
    ds->n = n;

    ds->parent = (int *)malloc(n * sizeof(int));
    ds->rank = (int *)calloc(n, sizeof(int));
    ds->size = (int *)malloc(n * sizeof(int));

    for (int i = 0; i < n; i++) {
        ds->parent[i] = i;
        ds->size[i] = 1;
    }
}

// Find ultimate parent with path compression
int findParent(DisjointSet *ds, int u) {
    if (ds->parent[u] == u)
        return u;

    ds->parent[u] = findParent(ds, ds->parent[u]);

    return ds->parent[u];
}

// Union by Rank
void unionByRank(DisjointSet *ds, int u, int v) {
    int pu = findParent(ds, u);
    int pv = findParent(ds, v);

    if (pu == pv)
        return;

    if (ds->rank[pu] < ds->rank[pv]) {
        ds->parent[pu] = pv;
    }
    else if (ds->rank[pv] < ds->rank[pu]) {
        ds->parent[pv] = pu;
    }
    else {
        ds->parent[pv] = pu;
        ds->rank[pu]++;
    }
}

// Union by Size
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

// Check whether two elements belong to the same set
int find(DisjointSet *ds, int u, int v) {
    return findParent(ds, u) == findParent(ds, v);
}

// Free allocated memory
void destroyDisjointSet(DisjointSet *ds) {
    free(ds->parent);
    free(ds->rank);
    free(ds->size);
}

int main() {
    int n = 7;

    DisjointSet ds;
    DisjointSetInit(&ds, n);

    unionByRank(&ds, 1, 2);
    unionByRank(&ds, 2, 3);

    unionBySize(&ds, 4, 5);
    unionBySize(&ds, 6, 5);

    printf("Are 1 and 3 in the same set? %s\n",
           find(&ds, 1, 3) ? "Yes" : "No");

    printf("Are 1 and 5 in the same set? %s\n",
           find(&ds, 1, 5) ? "Yes" : "No");

    printf("Are 4 and 6 in the same set? %s\n",
           find(&ds, 4, 6) ? "Yes" : "No");

    destroyDisjointSet(&ds);

    return 0;
}