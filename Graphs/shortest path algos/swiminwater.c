#include <stdio.h>
#include <stdlib.h>

#define MAX 100
#define INF 1000000000

typedef struct {
    int time;
    int row;
    int col;
} Node;

Node heap[MAX * MAX * 10];
int heapSize = 0;

// Insert into min heap
void push(int time, int row, int col) {
    int i = ++heapSize;

    while (i > 1 && heap[i / 2].time > time) {
        heap[i] = heap[i / 2];
        i /= 2;
    }

    heap[i].time = time;
    heap[i].row = row;
    heap[i].col = col;
}

// Remove minimum element
Node pop() {
    Node result = heap[1];
    Node last = heap[heapSize--];

    int i = 1, child;

    while (i * 2 <= heapSize) {
        child = i * 2;

        if (child + 1 <= heapSize &&
            heap[child + 1].time < heap[child].time) {
            child++;
        }

        if (last.time <= heap[child].time)
            break;

        heap[i] = heap[child];
        i = child;
    }

    heap[i] = last;

    return result;
}

int swimInWater(int n, int grid[MAX][MAX]) {

    int dist[MAX][MAX];

    heapSize = 0;

    // Initialize distances
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            dist[i][j] = INF;
        }
    }

    dist[0][0] = grid[0][0];

    push(grid[0][0], 0, 0);

    // Four directions: up, down, left, right
    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    while (heapSize > 0) {

        Node current = pop();

        int time = current.time;
        int r = current.row;
        int c = current.col;

        // Ignore outdated heap entries
        if (time != dist[r][c])
            continue;

        // Destination reached
        if (r == n - 1 && c == n - 1) {
            return time;
        }

        // Explore four neighbors
        for (int i = 0; i < 4; i++) {

            int nr = r + dr[i];
            int nc = c + dc[i];

            if (nr >= 0 && nr < n &&
                nc >= 0 && nc < n) {

                int newTime = time > grid[nr][nc]
                            ? time : grid[nr][nc];

                if (newTime < dist[nr][nc]) {

                    dist[nr][nc] = newTime;

                    push(newTime, nr, nc);
                }
            }
        }
    }

    return -1;
}

int main() {

    int n;
    int grid[MAX][MAX];

    printf("Enter grid size: ");
    scanf("%d", &n);

    printf("Enter grid elevations:\n");

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &grid[i][j]);
        }
    }

    printf("Minimum time: %d\n", swimInWater(n, grid));

    return 0;
}