#include <stdio.h>
#include <stdlib.h>

#define MAX 100005

typedef struct Node {
    int vertex;
    struct Node *next;
} Node;

Node *adj[MAX];

int tin[MAX], low[MAX];
int visited[MAX], isAP[MAX];
int timer = 0;

// Add undirected edge
void addEdge(int u, int v) {
    Node *a = (Node *)malloc(sizeof(Node));
    a->vertex = v;
    a->next = adj[u];
    adj[u] = a;

    Node *b = (Node *)malloc(sizeof(Node));
    b->vertex = u;
    b->next = adj[v];
    adj[v] = b;
}

// DFS to find articulation points
void dfs(int u, int parent) {

    visited[u] = 1;
    tin[u] = low[u] = timer++;

    int children = 0;

    Node *temp = adj[u];

    while (temp != NULL) {

        int v = temp->vertex;

        if (v == parent) {
            temp = temp->next;
            continue;
        }

        if (visited[v]) {
            if (tin[v] < low[u])
                low[u] = tin[v];
        }
        else {

            dfs(v, u);

            if (low[v] < low[u])
                low[u] = low[v];

            // Non-root articulation point
            if (parent != -1 && low[v] >= tin[u])
                isAP[u] = 1;

            children++;
        }

        temp = temp->next;
    }

    // Root articulation point
    if (parent == -1 && children > 1)
        isAP[u] = 1;
}

// Find all articulation points
void articulationPoints(int V) {

    for (int i = 0; i < V; i++) {
        visited[i] = 0;
        tin[i] = -1;
        low[i] = -1;
        isAP[i] = 0;
    }

    timer = 0;

    // Handle disconnected graphs
    for (int i = 0; i < V; i++) {
        if (!visited[i])
            dfs(i, -1);
    }

    int found = 0;

    printf("Articulation Points: ");

    // Ascending order
    for (int i = 0; i < V; i++) {
        if (isAP[i]) {
            printf("%d ", i);
            found = 1;
        }
    }

    if (!found)
        printf("-1");

    printf("\n");
}

int main() {

    int V = 5;

    for (int i = 0; i < V; i++)
        adj[i] = NULL;

    addEdge(0, 1);
    addEdge(1, 2);
    addEdge(2, 0);
    addEdge(1, 3);
    addEdge(3, 4);

    articulationPoints(V);

    return 0;
}