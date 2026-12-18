#include <stdio.h>
#include <stdlib.h>

#define MAX 100005

int visited[MAX];
int stack[MAX];
int top = -1;

// Add edge to adjacency list
typedef struct Node {
    int vertex;
    struct Node *next;
} Node;

void addEdge(Node **adj, int u, int v) {
    Node *newNode = (Node *)malloc(sizeof(Node));

    newNode->vertex = v;
    newNode->next = adj[u];

    adj[u] = newNode;
}

// First DFS: Store finishing order
void dfs1(int u, Node **adj) {
    visited[u] = 1;

    Node *temp = adj[u];

    while (temp != NULL) {
        int v = temp->vertex;

        if (!visited[v])
            dfs1(v, adj);

        temp = temp->next;
    }

    stack[++top] = u;
}

// Second DFS: Traverse reversed graph
void dfs2(int u, Node **transpose) {
    visited[u] = 1;

    Node *temp = transpose[u];

    while (temp != NULL) {
        int v = temp->vertex;

        if (!visited[v])
            dfs2(v, transpose);

        temp = temp->next;
    }
}

// Count Strongly Connected Components
int kosaraju(int V, Node **adj) {

    Node **transpose = (Node **)calloc(V, sizeof(Node *));

    // Step 1: First DFS
    for (int i = 0; i < V; i++)
        visited[i] = 0;

    top = -1;

    for (int i = 0; i < V; i++) {
        if (!visited[i])
            dfs1(i, adj);
    }

    // Step 2: Reverse the graph
    for (int u = 0; u < V; u++) {
        Node *temp = adj[u];

        while (temp != NULL) {
            addEdge(transpose, temp->vertex, u);
            temp = temp->next;
        }
    }

    // Step 3: DFS on reversed graph
    for (int i = 0; i < V; i++)
        visited[i] = 0;

    int sccCount = 0;

    while (top >= 0) {
        int node = stack[top--];

        if (!visited[node]) {
            dfs2(node, transpose);
            sccCount++;
        }
    }

    return sccCount;
}

int main() {

    int V = 5;

    Node **adj = (Node **)calloc(V, sizeof(Node *));

    addEdge(adj, 0, 1);
    addEdge(adj, 1, 2);
    addEdge(adj, 2, 0);
    addEdge(adj, 1, 3);
    addEdge(adj, 3, 4);

    printf("Number of Strongly Connected Components: %d\n",
           kosaraju(V, adj));

    return 0;
}