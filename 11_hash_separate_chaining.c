#include <stdio.h>
#include <stdlib.h>
#define SIZE 10

struct node
{
    int key;
    struct node *next;
};

struct node *table[SIZE];

int hash(int key)
{
    return key % SIZE;
}

/* CREATE */
void insert(int key)
{
    int i = hash(key);
    struct node *n = (struct node *)malloc(sizeof(struct node));
    n->key = key;
    n->next = table[i];
    table[i] = n;
    printf("%d inserted at index %d\n", key, i);
}

/* READ */
struct node *search(int key)
{
    struct node *p = table[hash(key)];
    while (p != NULL)
    {
        if (p->key == key)
            return p;
        p = p->next;
    }
    return NULL;
}

void display()
{
    int i;
    struct node *p;
    for (i = 0; i < SIZE; i++)
    {
        printf("%d: ", i);
        for (p = table[i]; p != NULL; p = p->next)
            printf("%d -> ", p->key);
        printf("NULL\n");
    }
}

/* DELETE */
void deleteKey(int key)
{
    int i = hash(key);
    struct node *cur = table[i], *prev = NULL;
    while (cur != NULL && cur->key != key)
    {
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL)
    {
        printf("Key not found\n");
        return;
    }
    if (prev == NULL)
        table[i] = cur->next;
    else
        prev->next = cur->next;
    free(cur);
    printf("%d deleted\n", key);
}

int main()
{
    int choice, x, y;
    while (1)
    {
        printf("\n--- HASH TABLE (SEPARATE CHAINING) ---\n");
        printf("1. Insert\n2. Search\n3. Update\n4. Delete\n5. Display\n6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            printf("Enter key: ");
            scanf("%d", &x);
            insert(x);
            break;
        case 2:
            printf("Enter key: ");
            scanf("%d", &x);
            if (search(x) != NULL)
                printf("Found at index %d\n", hash(x));
            else
                printf("Not found\n");
            break;
        case 3:
            printf("Enter old key and new key: ");
            scanf("%d %d", &x, &y);
            if (search(x) == NULL)
                printf("Old key not found\n");
            else
            {
                deleteKey(x);
                insert(y);
            }
            break;
        case 4:
            printf("Enter key: ");
            scanf("%d", &x);
            deleteKey(x);
            break;
        case 5:
            display();
            break;
        case 6:
            return 0;
        }
    }
}
