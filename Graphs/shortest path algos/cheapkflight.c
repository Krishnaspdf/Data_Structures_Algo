#include <stdio.h>
#include <limits.h>

#define MAX 1000

struct Flight {
    int from;
    int to;
    int price;
};

int cheapestFlight(int n, int flights[][3], int m,
                   int src, int dst, int k) {

    int dist[MAX];
    int temp[MAX];

    // Initialize distances
    for (int i = 0; i < n; i++) {
        dist[i] = INT_MAX;
    }

    dist[src] = 0;

    // At most k stops = k + 1 flights
    for (int i = 0; i <= k; i++) {

        // Copy previous distances
        for (int j = 0; j < n; j++) {
            temp[j] = dist[j];
        }

        // Relax all flights
        for (int j = 0; j < m; j++) {

            int u = flights[j][0];
            int v = flights[j][1];
            int price = flights[j][2];

            if (dist[u] != INT_MAX &&
                dist[u] + price < temp[v]) {

                temp[v] = dist[u] + price;
            }
        }

        // Update distances
        for (int j = 0; j < n; j++) {
            dist[j] = temp[j];
        }
    }

    if (dist[dst] == INT_MAX)
        return -1;

    return dist[dst];
}

int main() {
    int n, m;
    int flights[MAX][3];

    int src, dst, k;

    printf("Enter number of cities and flights: ");
    scanf("%d %d", &n, &m);

    printf("Enter flights (from to price):\n");

    for (int i = 0; i < m; i++) {
        scanf("%d %d %d",
              &flights[i][0],
              &flights[i][1],
              &flights[i][2]);
    }

    printf("Enter source, destination and K: ");
    scanf("%d %d %d", &src, &dst, &k);

    int result = cheapestFlight(n, flights, m, src, dst, k);

    printf("Cheapest price: %d\n", result);

    return 0;
}