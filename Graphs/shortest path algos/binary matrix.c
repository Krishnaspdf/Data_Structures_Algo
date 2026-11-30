#include <stdio.h>

#define MAX 100

int shortestPath(int grid[MAX][MAX], int n, int m,
                 int sr, int sc, int dr, int dc) {

    // Source or destination blocked
    if (grid[sr][sc] == 0 || grid[dr][dc] == 0)
        return -1;

    int dist[MAX][MAX];
    int queue[MAX * MAX][2];

    int front = 0, rear = 0;

    // Initialize distances
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            dist[i][j] = -1;
        }
    }

    // Start BFS
    dist[sr][sc] = 0;

    queue[rear][0] = sr;
    queue[rear][1] = sc;
    rear++;

    // Four directions
    int drx[] = {-1, 1, 0, 0};
    int dcx[] = {0, 0, -1, 1};

    while (front < rear) {
        int r = queue[front][0];
        int c = queue[front][1];
        front++;

        // Destination reached
        if (r == dr && c == dc)
            return dist[r][c];

        // Explore neighbors
        for (int k = 0; k < 4; k++) {
            int nr = r + drx[k];
            int nc = c + dcx[k];

            if (nr >= 0 && nr < n &&
                nc >= 0 && nc < m &&
                grid[nr][nc] == 1 &&
                dist[nr][nc] == -1) {

                dist[nr][nc] = dist[r][c] + 1;

                queue[rear][0] = nr;
                queue[rear][1] = nc;
                rear++;
            }
        }
    }

    return -1;
}

int main() {
    int n, m;
    int sr, sc, dr, dc;

    printf("Enter rows and columns: ");
    scanf("%d %d", &n, &m);

    int grid[MAX][MAX];

    printf("Enter the grid:\n");

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            scanf("%d", &grid[i][j]);
        }
    }

    printf("Enter source row and column: ");
    scanf("%d %d", &sr, &sc);

    printf("Enter destination row and column: ");
    scanf("%d %d", &dr, &dc);

    int result = shortestPath(grid, n, m, sr, sc, dr, dc);

    printf("Shortest distance: %d\n", result);

    return 0;
}