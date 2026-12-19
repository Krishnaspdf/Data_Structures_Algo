#include <stdio.h>
#include <stdlib.h>

#define MAX 100005

typedef struct Node {
    int vertex;
    struct Node *next;
} Node;

Node *adj[MAX];

int tin[MAX], low[MAX];
int timer = 0;

int bridges[MAX][2];
int bridgeCount = 0;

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

// Tarjan's DFS
void dfs(int u, int parent) {

    tin[u] = low[u] = timer++;

    Node *temp = adj[u];

    while (temp != NULL) {

        int v = temp->vertex;

        // Skip parent
        if (v == parent) {
            temp = temp->next;
            continue;
        }

        // If vertex is not visited
        if (tin[v] == -1) {

            dfs(v, u);

            // Update low value
            if (low[v] < low[u])
                low[u] = low[v];

            // Check bridge condition
            if (low[v] > tin[u]) {

                bridges[bridgeCount][0] = u;
                bridges[bridgeCount][1] = v;

                bridgeCount++;
            }
        }

        // Back edge
        else {

            if (tin[v] < low[u])
                low[u] = tin[v];
        }

        temp = temp->next;
    }
}

// Find critical connections
void criticalConnections(int n) {

    for (int i = 0; i < n; i++) {
        tin[i] = -1;
        low[i] = -1;
    }

    timer = 0;
    bridgeCount = 0;

    for (int i = 0; i < n; i++) {
        if (tin[i] == -1) {
            dfs(i, -1);
        }
    }
}

int main() {

    int n = 4;

    // Initialize adjacency list
    for (int i = 0; i < n; i++)
        adj[i] = NULL;

    // Connections
    addEdge(0, 1);
    addEdge(1, 2);
    addEdge(2, 0);
    addEdge(1, 3);

    criticalConnections(n);

    printf("Critical Connections:\n");

    for (int i = 0; i < bridgeCount; i++) {
        printf("[%d, %d]\n",
               bridges[i][0],
               bridges[i][1]);
    }

    return 0;
}