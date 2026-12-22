#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int frogJump(int n, int heights[], int k) {
    int dp[n];

    dp[0] = 0;

    for (int i = 1; i < n; i++) {
        dp[i] = INT_MAX;

        for (int j = i - 1; j >= 0 && j >= i - k; j--) {

            int energy = dp[j] + abs(heights[i] - heights[j]);

            if (energy < dp[i]) {
                dp[i] = energy;
            }
        }
    }

    return dp[n - 1];
}

int main() {
    int n, k;

    printf("Enter number of steps: ");
    scanf("%d", &n);

    int heights[n];

    printf("Enter heights of steps: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &heights[i]);
    }

    printf("Enter maximum jump distance k: ");
    scanf("%d", &k);

    printf("Minimum energy required: %d\n",
           frogJump(n, heights, k));

    return 0;
}