#include <stdio.h>

long long climbStairs(int n) {
    if (n <= 1)
        return 1;

    long long prev2 = 1;
    long long prev1 = 1;

    for (int i = 2; i <= n; i++) {
        long long curr = prev1 + prev2;

        prev2 = prev1;
        prev1 = curr;
    }

    return prev1;
}

int main() {
    int n;

    printf("Enter number of stairs: ");
    scanf("%d", &n);

    printf("Number of ways: %lld\n", climbStairs(n));

    return 0;
}