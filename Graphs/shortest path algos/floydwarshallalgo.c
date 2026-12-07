#include <stdio.h>

#define INF 1000000000

void floydWarshall(int V, int matrix[V][V]) {

    // Replace -1 with INF and set diagonal to 0
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {

            if (i == j) {
                matrix[i][j] = 0;
            }
            else if (matrix[i][j] == -1) {
                matrix[i][j] = INF;
            }
        }
    }

    // Floyd-Warshall Algorithm
    for (int k = 0; k < V; k++) {

        for (int i = 0; i < V; i++) {

            for (int j = 0; j < V; j++) {

                if (matrix[i][k] != INF &&
                    matrix[k][j] != INF) {

                    if (matrix[i][k] + matrix[k][j] <
                        matrix[i][j]) {

                        matrix[i][j] =
                            matrix[i][k] + matrix[k][j];
                    }
                }
            }
        }
    }

    // Convert INF back to -1
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {

            if (matrix[i][j] == INF) {
                matrix[i][j] = -1;
            }
        }
    }
}

int main() {

    int V;

    printf("Enter number of vertices: ");
    scanf("%d", &V);

    int matrix[V][V];

    printf("Enter adjacency matrix (-1 for no edge):\n");

    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            scanf("%d", &matrix[i][j]);
        }
    }

    floydWarshall(V, matrix);

    printf("Shortest distance matrix:\n");

    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }

    return 0;
}