#include <stdio.h>

int maxProfit(int prices[], int n) {

    int minPrice = prices[0];
    int maxProfit = 0;

    for (int i = 1; i < n; i++) {

        // Update minimum buying price
        if (prices[i] < minPrice) {
            minPrice = prices[i];
        }

        // Calculate today's profit
        int profit = prices[i] - minPrice;

        // Update maximum profit
        if (profit > maxProfit) {
            maxProfit = profit;
        }
    }

    return maxProfit;
}

int main() {

    int n;

    printf("Enter number of days: ");
    scanf("%d", &n);

    int prices[n];

    printf("Enter stock prices: ");

    for (int i = 0; i < n; i++) {
        scanf("%d", &prices[i]);
    }

    printf("Maximum profit: %d\n", maxProfit(prices, n));

    return 0;
}