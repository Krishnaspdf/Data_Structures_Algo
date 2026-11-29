#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX 1000
#define INF LLONG_MAX

struct Node {
    int vertex;
    int weight;
    struct Node *next;
};

struct HeapNode {
    int vertex;
    long long distance;
};

struct Node *adj[MAX];

struct HeapNode heap[MAX * MAX];
int heapSize = 0;

int parent[MAX];
long long dist[MAX];

// Add undirected edge
void addEdge(int u, int v, int w) {
    struct Node *newNode = malloc(sizeof(struct Node));

    newNode->vertex = v;
    newNode->weight = w;
    newNode->next = adj[u];
    adj[u] = newNode;

    newNode = malloc(sizeof(struct Node));

    newNode->vertex = u;
    newNode->weight = w;
    newNode->next = adj[v];
    adj[v] = newNode;
}

void swap(struct HeapNode *a, struct HeapNode *b) {
    struct HeapNode temp = *a;
    *a = *b;
    *b = temp;
}

// Insert into min heap
void insertHeap(int vertex, long long distance) {
    int i = heapSize++;

    heap[i].vertex = vertex;
    heap[i].distance = distance;

    while (i > 0) {
        int p = (i - 1) / 2;

        if (heap[p].distance <= heap[i].distance)
            break;

        swap(&heap[p], &heap[i]);
        i = p;
    }
}

// Extract minimum
struct HeapNode extractMin() {
    struct HeapNode result = heap[0];

    heap[0] = heap[--heapSize];

    int i = 0;

    while (1) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;

        if (left < heapSize &&
            heap[left].distance < heap[smallest].distance)
            smallest = left;

        if (right < heapSize &&
            heap[right].distance < heap[smallest].distance)
            smallest = right;

        if (smallest == i)
            break;

        swap(&heap[i], &heap[smallest]);
        i = smallest;
    }

    return result;
}

// Dijkstra's algorithm
void dijkstra(int n) {
    for (int i = 1; i <= n; i++) {
        dist[i] = INF;
        parent[i] = i;
    }

    heapSize = 0;
    dist[1] = 0;

    insertHeap(1, 0);

    while (heapSize > 0) {
        struct HeapNode current = extractMin();

        int u = current.vertex;

        if (current.distance != dist[u])
            continue;

        struct Node *temp = adj[u];

        while (temp != NULL) {
            int v = temp->vertex;
            int w = temp->weight;

            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;

                insertHeap(v, dist[v]);
            }

            temp = temp->next;
        }
    }
}

// Print shortest path
void shortestPath(int n) {
    if (dist[n] == INF) {
        printf("-1\n");
        return;
    }

    int path[MAX];
    int count = 0;

    int node = n;

    while (node != 1) {
        path[count++] = node;
        node = parent[node];
    }

    path[count++] = 1;

    // Reverse path
    printf("Shortest distance: %lld\n", dist[n]);
    printf("Shortest path: ");

    printf("%lld ", dist[n]);

    for (int i = count - 1; i >= 0; i--) {
        printf("%d ", path[i]);
    }

    printf("\n");
}

int main() {
    int n, m;

    printf("Enter vertices and edges: ");
    scanf("%d %d", &n, &m);

    for (int i = 1; i <= n; i++)
        adj[i] = NULL;

    printf("Enter edges (u v weight):\n");

    for (int i = 0; i < m; i++) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);

        addEdge(u, v, w);
    }

    dijkstra(n);

    shortestPath(n);

    return 0;
}