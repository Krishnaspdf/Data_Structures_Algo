#include <stdio.h>
#include <limits.h>

int min(int a, int b) {
    return (a < b) ? a : b;
}

int minFallingPathSum(int n, int matrix[n][n]) {

    int dp[n][n];

    // Base case: First row
    for (int j = 0; j < n; j++) {
        dp[0][j] = matrix[0][j];
    }

    // Fill remaining rows
    for (int i = 1; i < n; i++) {

        for (int j = 0; j < n; j++) {

            int up = dp[i - 1][j];

            int leftDiagonal = INT_MAX;
            int rightDiagonal = INT_MAX;

            if (j > 0) {
                leftDiagonal = dp[i - 1][j - 1];
            }

            if (j < n - 1) {
                rightDiagonal = dp[i - 1][j + 1];
            }

            dp[i][j] = matrix[i][j] +
                       min(up, min(leftDiagonal, rightDiagonal));
        }
    }

    // Find minimum in last row
    int answer = dp[n - 1][0];

    for (int j = 1; j < n; j++) {
        answer = min(answer, dp[n - 1][j]);
    }

    return answer;
}

int main() {

    int n;

    printf("Enter matrix size: ");
    scanf("%d", &n);

    int matrix[n][n];

    printf("Enter matrix elements:\n");

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &matrix[i][j]);
        }
    }

    printf("Minimum falling path sum: %d\n",
           minFallingPathSum(n, matrix));

    return 0;
}