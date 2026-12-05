#include <stdio.h>
#include <stdlib.h>

#define MAX 200005
#define MOD 1000000007
#define INF 1000000000000000000LL

typedef long long ll;

typedef struct {
    int to;
    int wt;
    int next;
} Edge;

typedef struct {
    ll dist;
    int node;
} HeapNode;

Edge edges[MAX * 2];
int head[MAX];
int edgeCount = 0;

HeapNode heap[MAX * 10];
int heapSize = 0;

void addEdge(int u, int v, int wt) {
    edges[edgeCount].to = v;
    edges[edgeCount].wt = wt;
    edges[edgeCount].next = head[u];
    head[u] = edgeCount++;
}

void push(ll dist, int node) {
    int i = ++heapSize;

    while (i > 1 && heap[i / 2].dist > dist) {
        heap[i] = heap[i / 2];
        i /= 2;
    }

    heap[i].dist = dist;
    heap[i].node = node;
}

HeapNode pop() {
    HeapNode result = heap[1];
    HeapNode last = heap[heapSize--];

    int i = 1, child;

    while (i * 2 <= heapSize) {
        child = i * 2;

        if (child + 1 <= heapSize &&
            heap[child + 1].dist < heap[child].dist) {
            child++;
        }

        if (last.dist <= heap[child].dist)
            break;

        heap[i] = heap[child];
        i = child;
    }

    heap[i] = last;

    return result;
}

int countPaths(int n, int roads[][3], int m) {
    for (int i = 0; i < n; i++)
        head[i] = -1;

    edgeCount = 0;
    heapSize = 0;

    for (int i = 0; i < m; i++) {
        int u = roads[i][0];
        int v = roads[i][1];
        int wt = roads[i][2];

        addEdge(u, v, wt);
        addEdge(v, u, wt);
    }

    ll dist[n];
    ll ways[n];

    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        ways[i] = 0;
    }

    dist[0] = 0;
    ways[0] = 1;

    push(0, 0);

    while (heapSize > 0) {
        HeapNode current = pop();

        ll d = current.dist;
        int u = current.node;

        if (d != dist[u])
            continue;

        for (int i = head[u]; i != -1; i = edges[i].next) {
            int v = edges[i].to;
            ll wt = edges[i].wt;

            ll newDist = d + wt;

            if (newDist < dist[v]) {
                dist[v] = newDist;
                ways[v] = ways[u];

                push(newDist, v);
            }
            else if (newDist == dist[v]) {
                ways[v] = (ways[v] + ways[u]) % MOD;
            }
        }
    }

    return ways[n - 1];
}

int main() {
    int n, m;

    printf("Enter number of intersections and roads: ");
    scanf("%d %d", &n, &m);

    int roads[m][3];

    printf("Enter roads (u v time):\n");

    for (int i = 0; i < m; i++) {
        scanf("%d %d %d",
              &roads[i][0],
              &roads[i][1],
              &roads[i][2]);
    }

    printf("Number of shortest paths: %d\n",
           countPaths(n, roads, m));

    return 0;
}