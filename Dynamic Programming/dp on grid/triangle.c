#include <stdio.h>

int min(int a, int b) {
    return (a < b) ? a : b;
}

int minimumTotal(int n, int triangle[n][n]) {

    int dp[n][n];

    // Copy the last row
    for (int j = 0; j < n; j++) {
        dp[n - 1][j] = triangle[n - 1][j];
    }

    // Calculate from bottom to top
    for (int i = n - 2; i >= 0; i--) {

        for (int j = 0; j <= i; j++) {

            int down = dp[i + 1][j];

            int diagonal = dp[i + 1][j + 1];

            dp[i][j] = triangle[i][j] +
                       min(down, diagonal);
        }
    }

    return dp[0][0];
}

int main() {

    int n;

    printf("Enter number of rows: ");
    scanf("%d", &n);

    int triangle[n][n];

    printf("Enter triangle elements:\n");

    for (int i = 0; i < n; i++) {
        for (int j = 0; j <= i; j++) {
            scanf("%d", &triangle[i][j]);
        }
    }

    printf("Minimum path sum: %d\n",
           minimumTotal(n, triangle));

    return 0;
}