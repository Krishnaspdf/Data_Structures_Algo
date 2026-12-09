#include <stdio.h>
#include <stdlib.h>

#define MAX 100005
#define INF 1000000000LL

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

// Add directed edge
void addEdge(int u, int v, int wt) {
    edges[edgeCount].to = v;
    edges[edgeCount].wt = wt;
    edges[edgeCount].next = head[u];
    head[u] = edgeCount++;
}

// Insert into min heap
void push(ll dist, int node) {
    int i = ++heapSize;

    while (i > 1 && heap[i / 2].dist > dist) {
        heap[i] = heap[i / 2];
        i /= 2;
    }

    heap[i].dist = dist;
    heap[i].node = node;
}

// Remove minimum element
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

int networkDelayTime(int times[][3], int E, int n, int k) {

    edgeCount = 0;
    heapSize = 0;

    // Initialize adjacency list
    for (int i = 1; i <= n; i++) {
        head[i] = -1;
    }

    // Build directed graph
    for (int i = 0; i < E; i++) {
        int u = times[i][0];
        int v = times[i][1];
        int wt = times[i][2];

        addEdge(u, v, wt);
    }

    ll dist[n + 1];

    for (int i = 1; i <= n; i++) {
        dist[i] = INF;
    }

    dist[k] = 0;

    push(0, k);

    // Dijkstra's Algorithm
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
                push(newDist, v);
            }
        }
    }

    // Find maximum shortest distance
    ll answer = 0;

    for (int i = 1; i <= n; i++) {

        if (dist[i] == INF)
            return -1;

        if (dist[i] > answer)
            answer = dist[i];
    }

    return (int)answer;
}

int main() {

    int n, E, k;

    printf("Enter number of nodes and edges: ");
    scanf("%d %d", &n, &E);

    int times[E][3];

    printf("Enter directed edges (u v weight):\n");

    for (int i = 0; i < E; i++) {
        scanf("%d %d %d",
              &times[i][0],
              &times[i][1],
              &times[i][2]);
    }

    printf("Enter source node: ");
    scanf("%d", &k);

    printf("Minimum time for all nodes to receive signal: %d\n",
           networkDelayTime(times, E, n, k));

    return 0;
}