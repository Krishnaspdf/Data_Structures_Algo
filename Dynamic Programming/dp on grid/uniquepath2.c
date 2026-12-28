#include <stdio.h>

int uniquePathsWithObstacles(int m, int n, int grid[m][n]) {

    int dp[m][n];

    // Initialize DP table with 0
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            dp[i][j] = 0;
        }
    }

    // If starting cell is blocked
    if (grid[0][0] == 1)
        return 0;

    dp[0][0] = 1;

    // Fill DP table
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {

            // Skip obstacle cells
            if (grid[i][j] == 1) {
                dp[i][j] = 0;
                continue;
            }

            // Add paths from top
            if (i > 0)
                dp[i][j] += dp[i - 1][j];

            // Add paths from left
            if (j > 0)
                dp[i][j] += dp[i][j - 1];
        }
    }

    return dp[m - 1][n - 1];
}

int main() {

    int m, n;

    printf("Enter rows and columns: ");
    scanf("%d %d", &m, &n);

    int grid[m][n];

    printf("Enter grid (0 = empty, 1 = obstacle):\n");

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &grid[i][j]);
        }
    }

    printf("Number of unique paths: %d\n",
           uniquePathsWithObstacles(m, n, grid));

    return 0;
}
