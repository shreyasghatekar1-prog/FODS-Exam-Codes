#include <stdio.h>
#define MAX 10

/* Undirected weighted graph using adjacency matrix.
   g[i][j] = 0 means no edge, otherwise it holds the weight. */
int g[MAX][MAX];
int visited[MAX];
int n;

/* CREATE */
void addVertex()
{
    n++;
    printf("Vertex %d added\n", n - 1);
}

void addEdge(int u, int v, int w)
{
    g[u][v] = w;
    g[v][u] = w;
    printf("Edge added\n");
}

/* READ */
void display()
{
    int i, j;
    printf("Adjacency matrix:\n   ");
    for (i = 0; i < n; i++)
        printf("%3d", i);
    printf("\n");
    for (i = 0; i < n; i++)
    {
        printf("%3d", i);
        for (j = 0; j < n; j++)
            printf("%3d", g[i][j]);
        printf("\n");
    }
}

void searchEdge(int u, int v)
{
    if (g[u][v] != 0)
        printf("Edge exists, weight = %d\n", g[u][v]);
    else
        printf("No edge between %d and %d\n", u, v);
}

void bfs(int s)
{
    int q[MAX], f = 0, r = 0, i, u;
    for (i = 0; i < n; i++)
        visited[i] = 0;
    q[r++] = s;
    visited[s] = 1;
    while (f < r)
    {
        u = q[f++];
        printf("%d ", u);
        for (i = 0; i < n; i++)
            if (g[u][i] != 0 && visited[i] == 0)
            {
                visited[i] = 1;
                q[r++] = i;
            }
    }
    printf("\n");
}

void dfs(int u)
{
    int i;
    visited[u] = 1;
    printf("%d ", u);
    for (i = 0; i < n; i++)
        if (g[u][i] != 0 && visited[i] == 0)
            dfs(i);
}

/* UPDATE */
void updateEdge(int u, int v, int w)
{
    if (g[u][v] == 0)
    {
        printf("Edge does not exist\n");
        return;
    }
    g[u][v] = w;
    g[v][u] = w;
    printf("Edge updated\n");
}

/* DELETE */
void deleteEdge(int u, int v)
{
    if (g[u][v] == 0)
    {
        printf("Edge does not exist\n");
        return;
    }
    g[u][v] = 0;
    g[v][u] = 0;
    printf("Edge deleted\n");
}

void deleteVertex(int v)
{
    int i, j;
    for (i = v; i < n - 1; i++)
        for (j = 0; j < n; j++)
            g[i][j] = g[i + 1][j];
    for (j = v; j < n - 1; j++)
        for (i = 0; i < n - 1; i++)
            g[i][j] = g[i][j + 1];
    for (i = 0; i < n; i++)
    {
        g[i][n - 1] = 0;
        g[n - 1][i] = 0;
    }
    n--;
    printf("Vertex deleted (higher vertices are renumbered)\n");
}

int main()
{
    int choice, u, v, w, i;
    printf("Enter number of vertices (max %d): ", MAX);
    scanf("%d", &n);
    while (1)
    {
        printf("\n--- CRUD ON GRAPH (ADJACENCY MATRIX) ---\n");
        printf("1. Add vertex\n2. Add edge\n3. Display\n4. Search edge\n");
        printf("5. Update edge weight\n6. Delete edge\n7. Delete vertex\n");
        printf("8. BFS\n9. DFS\n10. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            addVertex();
            break;
        case 2:
            printf("Enter u v weight: ");
            scanf("%d %d %d", &u, &v, &w);
            addEdge(u, v, w);
            break;
        case 3:
            display();
            break;
        case 4:
            printf("Enter u v: ");
            scanf("%d %d", &u, &v);
            searchEdge(u, v);
            break;
        case 5:
            printf("Enter u v new_weight: ");
            scanf("%d %d %d", &u, &v, &w);
            updateEdge(u, v, w);
            break;
        case 6:
            printf("Enter u v: ");
            scanf("%d %d", &u, &v);
            deleteEdge(u, v);
            break;
        case 7:
            printf("Enter vertex: ");
            scanf("%d", &v);
            deleteVertex(v);
            break;
        case 8:
            printf("Enter start vertex: ");
            scanf("%d", &u);
            printf("BFS: ");
            bfs(u);
            break;
        case 9:
            printf("Enter start vertex: ");
            scanf("%d", &u);
            for (i = 0; i < n; i++)
                visited[i] = 0;
            printf("DFS: ");
            dfs(u);
            printf("\n");
            break;
        case 10:
            return 0;
        }
    }
}
