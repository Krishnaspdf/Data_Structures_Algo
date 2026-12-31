#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int max(int a, int b) {
    return (a > b) ? a : b;
}

int cherryPickup(int rows, int cols, int grid[rows][cols]) {

    int dp[rows][cols][cols];

    // Initialize last row
    for (int j1 = 0; j1 < cols; j1++) {

        for (int j2 = 0; j2 < cols; j2++) {

            if (j1 == j2)
                dp[rows - 1][j1][j2] = grid[rows - 1][j1];

            else
                dp[rows - 1][j1][j2] =
                    grid[rows - 1][j1] +
                    grid[rows - 1][j2];
        }
    }

    // Calculate from bottom to top
    for (int i = rows - 2; i >= 0; i--) {

        for (int j1 = 0; j1 < cols; j1++) {

            for (int j2 = 0; j2 < cols; j2++) {

                int maxi = INT_MIN;

                // Try all 9 movement combinations
                for (int d1 = -1; d1 <= 1; d1++) {

                    for (int d2 = -1; d2 <= 1; d2++) {

                        int nextJ1 = j1 + d1;
                        int nextJ2 = j2 + d2;

                        // Check grid boundaries
                        if (nextJ1 >= 0 && nextJ1 < cols &&
                            nextJ2 >= 0 && nextJ2 < cols) {

                            maxi = max(maxi,
                                dp[i + 1][nextJ1][nextJ2]);
                        }
                    }
                }

                int cherries;

                if (j1 == j2)
                    cherries = grid[i][j1];
                else
                    cherries = grid[i][j1] + grid[i][j2];

                dp[i][j1][j2] = cherries + maxi;
            }
        }
    }

    return dp[0][0][cols - 1];
}

int main() {

    int rows, cols;

    printf("Enter rows and columns: ");
    scanf("%d %d", &rows, &cols);

    int grid[rows][cols];

    printf("Enter grid elements:\n");

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            scanf("%d", &grid[i][j]);
        }
    }

    printf("Maximum cherries collected: %d\n",
           cherryPickup(rows, cols, grid));

    return 0;
}