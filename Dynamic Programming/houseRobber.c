#include <stdio.h>

int rob(int nums[], int n) {
    if (n == 0)
        return 0;

    if (n == 1)
        return nums[0];

    int prev2 = nums[0];
    int prev1 = (nums[0] > nums[1]) ? nums[0] : nums[1];

    for (int i = 2; i < n; i++) {

        int pick = nums[i] + prev2;
        int notPick = prev1;

        int curr = (pick > notPick) ? pick : notPick;

        prev2 = prev1;
        prev1 = curr;
    }

    return prev1;
}

int main() {
    int n;

    printf("Enter number of houses: ");
    scanf("%d", &n);

    int nums[n];

    printf("Enter money in each house: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &nums[i]);
    }

    printf("Maximum money robbed: %d\n", rob(nums, n));

    return 0;
}