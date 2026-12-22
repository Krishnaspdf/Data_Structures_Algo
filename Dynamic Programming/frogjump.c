#include <stdio.h>
#include <stdlib.h>

int frogJump(int n, int heights[]) {

    if (n <= 1)
        return 0;

    int prev2 = 0;
    int prev1 = abs(heights[1] - heights[0]);

    for (int i = 2; i < n; i++) {

        int left = prev1 + abs(heights[i] - heights[i - 1]);

        int right = prev2 + abs(heights[i] - heights[i - 2]);

        int curr = (left < right) ? left : right;

        prev2 = prev1;
        prev1 = curr;
    }

    return prev1;
}

int main() {

    int n;

    printf("Enter number of steps: ");
    scanf("%d", &n);

    int heights[n];

    printf("Enter heights: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &heights[i]);
    }

    printf("Minimum energy required: %d\n", frogJump(n, heights));

    return 0;
}
