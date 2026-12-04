#include <stdio.h>

#define MOD 100000

int minimumMultiplications(int arr[], int n, int start, int end) {
    int dist[MOD];
    int queue[MOD];

    for (int i = 0; i < MOD; i++) {
        dist[i] = -1;
    }

    int front = 0, rear = 0;

    queue[rear++] = start;
    dist[start] = 0;

    while (front < rear) {
        int current = queue[front++];

        if (current == end) {
            return dist[current];
        }

        for (int i = 0; i < n; i++) {
            int next = (current * arr[i]) % MOD;

            if (dist[next] == -1) {
                dist[next] = dist[current] + 1;
                queue[rear++] = next;

                if (next == end) {
                    return dist[next];
                }
            }
        }
    }

    return -1;
}

int main() {
    int n, start, end;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    int arr[n];

    printf("Enter array elements: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    printf("Enter start and end: ");
    scanf("%d %d", &start, &end);

    printf("Minimum steps: %d\n",
           minimumMultiplications(arr, n, start, end));

    return 0;
}