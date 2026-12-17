#include <stdio.h>
#include <stdlib.h>

#define MAX 20005
#define OFFSET 10001

int parent[MAX];
int size[MAX];
int used[MAX];

// Initialize DSU
void init() {
    for (int i = 0; i < MAX; i++) {
        parent[i] = i;
        size[i] = 1;
        used[i] = 0;
    }
}

// Find with path compression
int findParent(int u) {
    if (parent[u] == u)
        return u;

    return parent[u] = findParent(parent[u]);
}

// Union by size
void unionBySize(int u, int v) {
    int pu = findParent(u);
    int pv = findParent(v);

    if (pu == pv)
        return;

    if (size[pu] < size[pv]) {
        parent[pu] = pv;
        size[pv] += size[pu];
    }
    else {
        parent[pv] = pu;
        size[pu] += size[pv];
    }
}

// Maximum stones that can be removed
int removeStones(int stones[][2], int n) {

    init();

    // Connect row and column nodes
    for (int i = 0; i < n; i++) {

        int row = stones[i][0];
        int col = stones[i][1] + OFFSET;

        unionBySize(row, col);

        used[row] = 1;
        used[col] = 1;
    }

    // Count connected components
    int components = 0;

    for (int i = 0; i < MAX; i++) {
        if (used[i] && findParent(i) == i)
            components++;
    }

    return n - components;
}

int main() {

    int stones[][2] = {
        {0, 0},
        {0, 1},
        {1, 0},
        {1, 2},
        {2, 1},
        {2, 2}
    };

    int n = sizeof(stones) / sizeof(stones[0]);

    printf("Maximum stones removed: %d\n",
           removeStones(stones, n));

    return 0;
}