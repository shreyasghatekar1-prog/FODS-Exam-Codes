#include <stdio.h>
#define SIZE 5

int queue[SIZE];
int front = 0, rear = -1, count = 0;

void enqueue(int x)
{
    if (count == SIZE)
    {
        printf("Queue is full\n");
        return;
    }
    rear = (rear + 1) % SIZE;
    queue[rear] = x;
    count++;
    printf("%d inserted\n", x);
}

void dequeue()
{
    if (count == 0)
    {
        printf("Queue is empty\n");
        return;
    }
    printf("%d deleted\n", queue[front]);
    front = (front + 1) % SIZE;
    count--;
}

void peek()
{
    if (count == 0)
        printf("Queue is empty\n");
    else
        printf("Front element: %d\n", queue[front]);
}

void display()
{
    int i;
    if (count == 0)
    {
        printf("Queue is empty\n");
        return;
    }
    printf("Queue: ");
    for (i = 0; i < count; i++)
        printf("%d ", queue[(front + i) % SIZE]);
    printf("\n");
}

int main()
{
    int choice, x;
    while (1)
    {
        printf("\n--- QUEUE USING ARRAY ---\n");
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
