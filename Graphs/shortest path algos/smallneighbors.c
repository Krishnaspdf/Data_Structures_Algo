#include <stdio.h>

#define MAX 100
#define INF 1000000000

int findTheCity(int n, int edges[][3], int m, int distanceThreshold) {

    int dist[MAX][MAX];

    // Initialize distance matrix
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {

            if (i == j)
                dist[i][j] = 0;
            else
                dist[i][j] = INF;
        }
    }

    // Add bidirectional edges
    for (int i = 0; i < m; i++) {

        int u = edges[i][0];
        int v = edges[i][1];
        int wt = edges[i][2];

        if (wt < dist[u][v]) {
            dist[u][v] = wt;
            dist[v][u] = wt;
        }
    }

    // Floyd-Warshall Algorithm
    for (int k = 0; k < n; k++) {

        for (int i = 0; i < n; i++) {

            for (int j = 0; j < n; j++) {

                if (dist[i][k] != INF &&
                    dist[k][j] != INF) {

                    if (dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] =
                            dist[i][k] + dist[k][j];
                    }
                }
            }
        }
    }

    int answer = -1;
    int minCount = INF;

    // Count reachable cities for every city
    for (int i = 0; i < n; i++) {

        int count = 0;

        for (int j = 0; j < n; j++) {

            if (i != j && dist[i][j] <= distanceThreshold) {
                count++;
            }
        }

        // <= ensures that ties select the greatest index
        if (count <= minCount) {
            minCount = count;
            answer = i;
        }
    }

    return answer;
}

int main() {

    int n, m, distanceThreshold;

    printf("Enter number of cities and edges: ");
    scanf("%d %d", &n, &m);

    int edges[m][3];

    printf("Enter edges (u v weight):\n");

    for (int i = 0; i < m; i++) {
        scanf("%d %d %d",
              &edges[i][0],
              &edges[i][1],
              &edges[i][2]);
    }

    printf("Enter distance threshold: ");
    scanf("%d", &distanceThreshold);

    printf("City with minimum reachable cities: %d\n",
           findTheCity(n, edges, m, distanceThreshold));

    return 0;
}