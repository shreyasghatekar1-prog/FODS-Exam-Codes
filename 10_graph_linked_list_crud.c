#include <stdio.h>
#include <stdlib.h>
#define MAX 10

/* Undirected weighted graph using adjacency list */
struct node
{
    int dest, weight;
    struct node *next;
};

struct node *adj[MAX];
int visited[MAX];
int n;

struct node *findEdge(int u, int v)
{
    struct node *p = adj[u];
    while (p != NULL)
    {
        if (p->dest == v)
            return p;
        p = p->next;
    }
    return NULL;
}

void insertOne(int u, int v, int w)
{
    struct node *t = (struct node *)malloc(sizeof(struct node));
    t->dest = v;
    t->weight = w;
    t->next = adj[u];
    adj[u] = t;
}

void removeOne(int u, int v)
{
    struct node *cur = adj[u], *prev = NULL;
    while (cur != NULL && cur->dest != v)
    {
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL)
        return;
    if (prev == NULL)
        adj[u] = cur->next;
    else
        prev->next = cur->next;
    free(cur);
}

/* CREATE */
void addVertex()
{
    adj[n] = NULL;
    n++;
    printf("Vertex %d added\n", n - 1);
}

void addEdge(int u, int v, int w)
{
    if (findEdge(u, v) != NULL)
    {
        printf("Edge already exists (use update)\n");
        return;
    }
    insertOne(u, v, w);
    insertOne(v, u, w);
    printf("Edge added\n");
}

/* READ */
void display()
{
    int i;
    struct node *p;
    for (i = 0; i < n; i++)
    {
        printf("%d: ", i);
        for (p = adj[i]; p != NULL; p = p->next)
            printf("-> %d(w=%d) ", p->dest, p->weight);
        printf("-> NULL\n");
    }
}

void searchEdge(int u, int v)
{
    struct node *p = findEdge(u, v);
    if (p != NULL)
        printf("Edge exists, weight = %d\n", p->weight);
    else
        printf("No edge between %d and %d\n", u, v);
}

void bfs(int s)
{
    int q[MAX], f = 0, r = 0, i, u;
    struct node *p;
    for (i = 0; i < n; i++)
        visited[i] = 0;
    q[r++] = s;
    visited[s] = 1;
    while (f < r)
    {
        u = q[f++];
        printf("%d ", u);
        for (p = adj[u]; p != NULL; p = p->next)
            if (visited[p->dest] == 0)
            {
                visited[p->dest] = 1;
                q[r++] = p->dest;
            }
    }
    printf("\n");
}

void dfs(int u)
{
    struct node *p;
    visited[u] = 1;
    printf("%d ", u);
    for (p = adj[u]; p != NULL; p = p->next)
        if (visited[p->dest] == 0)
            dfs(p->dest);
}

/* UPDATE */
void updateEdge(int u, int v, int w)
{
    struct node *a = findEdge(u, v), *b = findEdge(v, u);
    if (a == NULL)
    {
        printf("Edge does not exist\n");
        return;
    }
    a->weight = w;
    b->weight = w;
    printf("Edge updated\n");
}

/* DELETE */
void deleteEdge(int u, int v)
{
    if (findEdge(u, v) == NULL)
    {
        printf("Edge does not exist\n");
        return;
    }
    removeOne(u, v);
    removeOne(v, u);
    printf("Edge deleted\n");
}

void deleteVertex(int v)
{
    int i;
    struct node *p, *t;
    for (i = 0; i < n; i++)
        if (i != v)
            removeOne(i, v);
    p = adj[v];
    while (p != NULL)
    {
        t = p;
        p = p->next;
        free(t);
    }
    for (i = v; i < n - 1; i++)
        adj[i] = adj[i + 1];
    adj[n - 1] = NULL;
    n--;
    for (i = 0; i < n; i++)
        for (p = adj[i]; p != NULL; p = p->next)
            if (p->dest > v)
                p->dest--;
    printf("Vertex deleted (higher vertices are renumbered)\n");
}

int main()
{
    int choice, u, v, w, i;
    printf("Enter number of vertices (max %d): ", MAX);
    scanf("%d", &n);
    while (1)
    {
        printf("\n--- CRUD ON GRAPH (ADJACENCY LIST) ---\n");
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
