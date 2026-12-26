#include <stdio.h>

int max(int a, int b) {
    return (a > b) ? a : b;
}

int ninjaTraining(int n, int points[][3]) {

    int dp[n][4];

    // Base case: First day
    dp[0][0] = max(points[0][1], points[0][2]);

    dp[0][1] = max(points[0][0], points[0][2]);

    dp[0][2] = max(points[0][0], points[0][1]);

    dp[0][3] = max(points[0][0],
                   max(points[0][1], points[0][2]));

    // Calculate for remaining days
    for (int day = 1; day < n; day++) {

        for (int last = 0; last < 4; last++) {

            dp[day][last] = 0;

            for (int task = 0; task < 3; task++) {

                if (task != last) {

                    int activity =
                        points[day][task] + dp[day - 1][task];

                    dp[day][last] =
                        max(dp[day][last], activity);
                }
            }
        }
    }

    return dp[n - 1][3];
}

int main() {

    int n;

    printf("Enter number of days: ");
    scanf("%d", &n);

    int points[n][3];

    printf("Enter merit points for each activity:\n");

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < 3; j++) {
            scanf("%d", &points[i][j]);
        }
    }

    printf("Maximum merit points: %d\n",
           ninjaTraining(n, points));

    return 0;
}