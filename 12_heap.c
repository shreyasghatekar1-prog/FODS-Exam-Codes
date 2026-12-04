#include <stdio.h>
#define MAX 50

int heap[MAX];
int size = 0;
int type; /* 1 = Max Heap, 2 = Min Heap */

/* returns 1 if a should be above b in the heap */
int higher(int a, int b)
{
    if (type == 1)
        return a > b;
    return a < b;
}

void swap(int *a, int *b)
{
    int t = *a;
    *a = *b;
    *b = t;
}

void insert(int x)
{
    int i;
    if (size == MAX)
    {
        printf("Heap is full\n");
        return;
    }
    i = size++;
    heap[i] = x;
    while (i > 0 && higher(heap[i], heap[(i - 1) / 2]))
    {
        swap(&heap[i], &heap[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
    printf("%d inserted\n", x);
}

void deleteRoot()
{
    int i = 0, l, r, top;
    if (size == 0)
    {
        printf("Heap is empty\n");
        return;
    }
    printf("%d deleted\n", heap[0]);
    heap[0] = heap[--size];
    while (1)
    {
        l = 2 * i + 1;
        r = 2 * i + 2;
        top = i;
        if (l < size && higher(heap[l], heap[top]))
            top = l;
        if (r < size && higher(heap[r], heap[top]))
            top = r;
        if (top == i)
            break;
        swap(&heap[i], &heap[top]);
        i = top;
    }
}

void peek()
{
    if (size == 0)
        printf("Heap is empty\n");
    else
        printf("Root element: %d\n", heap[0]);
}

void display()
{
    int i;
    if (size == 0)
    {
        printf("Heap is empty\n");
        return;
    }
    printf("Heap (array form): ");
    for (i = 0; i < size; i++)
        printf("%d ", heap[i]);
    printf("\n");
}

int main()
{
    int choice, x;
    printf("1. Max Heap\n2. Min Heap\nEnter type: ");
    scanf("%d", &type);
    while (1)
    {
        printf("\n--- HEAP ---\n");
        printf("1. Insert\n2. Delete root\n3. Peek\n4. Display\n5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            printf("Enter value: ");
            scanf("%d", &x);
            insert(x);
            break;
        case 2:
            deleteRoot();
            break;
        case 3:
            peek();
            break;
        case 4:
            display();
            break;
        case 5:
            return 0;
        }
    }
}
