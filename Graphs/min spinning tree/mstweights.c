#include <stdio.h>
#include <stdlib.h>

#define MAX 100005

typedef struct {
    int vertex;
    int weight;
} Edge;

typedef struct {
    int vertex;
    int weight;
} Node;

typedef struct {
    Node arr[MAX * 2];
    int size;
} MinHeap;

void swap(Node *a, Node *b) {
    Node temp = *a;
    *a = *b;
    *b = temp;
}

void push(MinHeap *h, int vertex, int weight) {
    int i = ++h->size;

    h->arr[i].vertex = vertex;
    h->arr[i].weight = weight;

    while (i > 1 && h->arr[i].weight < h->arr[i / 2].weight) {
        swap(&h->arr[i], &h->arr[i / 2]);
        i /= 2;
    }
}

Node pop(MinHeap *h) {
    Node result = h->arr[1];

    h->arr[1] = h->arr[h->size--];

    int i = 1;

    while (1) {
        int smallest = i;
        int left = 2 * i;
        int right = 2 * i + 1;

        if (left <= h->size &&
            h->arr[left].weight < h->arr[smallest].weight)
            smallest = left;

        if (right <= h->size &&
            h->arr[right].weight < h->arr[smallest].weight)
            smallest = right;

        if (smallest == i)
            break;

        swap(&h->arr[i], &h->arr[smallest]);
        i = smallest;
    }

    return result;
}

long long spanningTree(int V, Edge **adj, int *degree) {
    int visited[V];

    for (int i = 0; i < V; i++)
        visited[i] = 0;

    MinHeap heap;
    heap.size = 0;

    push(&heap, 0, 0);

    long long mstSum = 0;

    while (heap.size > 0) {
        Node current = pop(&heap);

        int u = current.vertex;
        int wt = current.weight;

        if (visited[u])
            continue;

        visited[u] = 1;
        mstSum += wt;

        for (int i = 0; i < degree[u]; i++) {
            int v = adj[u][i].vertex;
            int weight = adj[u][i].weight;

            if (!visited[v])
                push(&heap, v, weight);
        }
    }

    return mstSum;
}

int main() {
    int V = 5;

    int degree[] = {2, 3, 2, 3, 2};

    Edge e0[] = {{1, 2}, {3, 6}};
    Edge e1[] = {{0, 2}, {2, 3}, {3, 8}};
    Edge e2[] = {{1, 3}, {4, 7}};
    Edge e3[] = {{0, 6}, {1, 8}, {4, 9}};
    Edge e4[] = {{2, 7}, {3, 9}};

    Edge *adj[] = {e0, e1, e2, e3, e4};

    printf("Minimum Spanning Tree Weight: %lld\n",
           spanningTree(V, adj, degree));

    return 0;
}