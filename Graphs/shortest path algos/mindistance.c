#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX 100

struct HeapNode {
    int row;
    int col;
    int effort;
};

struct HeapNode heap[MAX * MAX * 10];
int heapSize = 0;

void swap(struct HeapNode *a, struct HeapNode *b) {
    struct HeapNode temp = *a;
    *a = *b;
    *b = temp;
}

// Insert into min heap
void insertHeap(int r, int c, int effort) {
    int i = heapSize++;

    heap[i].row = r;
    heap[i].col = c;
    heap[i].effort = effort;

    while (i > 0) {
        int parent = (i - 1) / 2;

        if (heap[parent].effort <= heap[i].effort)
            break;

        swap(&heap[parent], &heap[i]);
        i = parent;
    }
}

// Extract minimum
struct HeapNode extractMin() {
    struct HeapNode min = heap[0];

    heap[0] = heap[--heapSize];

    int i = 0;

    while (1) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;

        if (left < heapSize &&
            heap[left].effort < heap[smallest].effort)
            smallest = left;

        if (right < heapSize &&
            heap[right].effort < heap[smallest].effort)
            smallest = right;

        if (smallest == i)
            break;

        swap(&heap[i], &heap[smallest]);
        i = smallest;
    }

    return min;
}

int minimumEffort(int heights[MAX][MAX], int rows, int cols) {
    int dist[MAX][MAX];

    // Initialize distances
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            dist[i][j] = INT_MAX;
        }
    }

    dist[0][0] = 0;

    heapSize = 0;
    insertHeap(0, 0, 0);

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    while (heapSize > 0) {
        struct HeapNode current = extractMin();

        int r = current.row;
        int c = current.col;
        int effort = current.effort;

        // Ignore outdated entries
        if (effort > dist[r][c])
            continue;

        // Destination reached
        if (r == rows - 1 && c == cols - 1)
            return effort;

        // Explore neighbors
        for (int k = 0; k < 4; k++) {
            int nr = r + dr[k];
            int nc = c + dc[k];

            if (nr >= 0 && nr < rows &&
                nc >= 0 && nc < cols) {

                int difference = abs(
                    heights[r][c] - heights[nr][nc]
                );

                int newEffort = effort > difference
                              ? effort
                              : difference;

                if (newEffort < dist[nr][nc]) {
                    dist[nr][nc] = newEffort;

                    insertHeap(nr, nc, newEffort);
                }
            }
        }
    }

    return 0;
}

int main() {
    int rows, cols;
    int heights[MAX][MAX];

    printf("Enter rows and columns: ");
    scanf("%d %d", &rows, &cols);

    printf("Enter heights:\n");

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            scanf("%d", &heights[i][j]);
        }
    }

    int result = minimumEffort(heights, rows, cols);

    printf("Minimum effort: %d\n", result);

    return 0;
}