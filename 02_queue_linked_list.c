#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *next;
};

struct node *front = NULL, *rear = NULL;

void enqueue(int x)
{
    struct node *n = (struct node *)malloc(sizeof(struct node));
    n->data = x;
    n->next = NULL;
    if (rear == NULL)
        front = rear = n;
    else
    {
        rear->next = n;
        rear = n;
    }
    printf("%d inserted\n", x);
}

void dequeue()
{
    struct node *t;
    if (front == NULL)
    {
        printf("Queue is empty\n");
        return;
    }
    t = front;
    printf("%d deleted\n", t->data);
    front = front->next;
    if (front == NULL)
        rear = NULL;
    free(t);
}

void peek()
{
    if (front == NULL)
        printf("Queue is empty\n");
    else
        printf("Front element: %d\n", front->data);
}

void display()
{
    struct node *t = front;
    if (t == NULL)
    {
        printf("Queue is empty\n");
        return;
    }
    printf("Queue: ");
    while (t != NULL)
    {
        printf("%d ", t->data);
        t = t->next;
    }
    printf("\n");
}

int main()
{
    int choice, x;
    while (1)
    {
        printf("\n--- QUEUE USING LINKED LIST ---\n");
        printf("1. Enqueue\n2. Dequeue\n3. Peek\n4. Display\n5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            printf("Enter value: ");
            scanf("%d", &x);
            enqueue(x);
            break;
        case 2:
            dequeue();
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
