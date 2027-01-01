#include <stdio.h>

int min(int a, int b) {
    return (a < b) ? a : b;
}

int countSquares(int m, int n, int matrix[m][n]) {

    int dp[m][n];
    int total = 0;

    for (int i = 0; i < m; i++) {

        for (int j = 0; j < n; j++) {

            if (matrix[i][j] == 0) {
                dp[i][j] = 0;
            }

            else if (i == 0 || j == 0) {
                dp[i][j] = 1;
            }

            else {
                dp[i][j] = 1 + min(
                    dp[i - 1][j],
                    min(dp[i][j - 1],
                        dp[i - 1][j - 1])
                );
            }

            total += dp[i][j];
        }
    }

    return total;
}

int main() {

    int m, n;

    printf("Enter rows and columns: ");
    scanf("%d %d", &m, &n);

    int matrix[m][n];

    printf("Enter matrix elements:\n");

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &matrix[i][j]);
        }
    }

    printf("Total square submatrices: %d\n",
           countSquares(m, n, matrix));

    return 0;
}
