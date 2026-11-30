#include <stdio.h>
#define MAX 20
#define INF 9999
int main() {
    int n, cost[MAX][MAX], visited[MAX] = {0};
    int i, j, u, v, min, edges = 1, total = 0;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter cost matrix (enter 0 if no edge):\n");
    for (i = 1; i <= n; i++) {
        for (j = 1; j <= n; j++) {
            scanf("%d", &cost[i][j]);
            if (cost[i][j] == 0)
                cost[i][j] = INF;
        }
    }
    visited[1] = 1;
    printf("\nEdges in the Minimum Spanning Tree:\n");

    while (edges < n) {
        min = INF;
        for (i = 1; i <= n; i++) {
            if (visited[i]) {
                for (j = 1; j <= n; j++) {
                    if (!visited[j] && cost[i][j] < min) {
                        min = cost[i][j];
                        u = i;
                        v = j;
                    }
                }
            }
        }
        if (min == INF) {
            printf("Graph is not connected.\n");
            return 1;
        }
        printf("Edge %d: (%d -> %d)  cost = %d\n", edges, u, v, min);
        total += min;
        visited[v] = 1;
        edges++;
    }
    printf("\nMinimum cost = %d\n", total);
    return 0;
}
