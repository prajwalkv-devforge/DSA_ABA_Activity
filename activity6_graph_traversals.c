/* Activity 6: Graph Traversals using Adjacency Matrix - BFS and DFS */
#include <stdio.h>
#define V 5

int graph[V][V] = {
    {0,1,1,0,0},
    {1,0,0,1,0},
    {1,0,0,1,1},
    {0,1,1,0,1},
    {0,0,1,1,0}
};
void bfs(int start) {
    int visited[V] = {0}, queue[V], front = 0, rear = 0;
    visited[start] = 1; queue[rear++] = start;
    printf("BFS: ");
    while (front < rear) {
        int u = queue[front++];
        printf("%d ", u);
        for (int v = 0; v < V; v++)
            if (graph[u][v] && !visited[v]) {
                visited[v] = 1; queue[rear++] = v;
            }
    }
    printf("\n");
}
void dfsVisit(int u, int visited[]) {
    visited[u] = 1; printf("%d ", u);
    for (int v = 0; v < V; v++)
        if (graph[u][v] && !visited[v]) dfsVisit(v, visited);
}
void dfs(int start) {
    int visited[V] = {0};
    printf("DFS: "); dfsVisit(start, visited); printf("\n");
}
int main(void) {
    printf("Graph vertices: 0 to 4; starting vertex: 0\n");
    bfs(0);
    dfs(0);
    return 0;
}