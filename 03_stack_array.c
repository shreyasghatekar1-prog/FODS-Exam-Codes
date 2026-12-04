#include <stdio.h>
#define SIZE 5

int stack[SIZE];
int top = -1;

void push(int x)
{
    if (top == SIZE - 1)
    {
        printf("Stack overflow\n");
        return;
    }
    stack[++top] = x;
    printf("%d pushed\n", x);
}

void pop()
{
    if (top == -1)
    {
        printf("Stack underflow\n");
        return;
    }
    printf("%d popped\n", stack[top--]);
}

void peek()
{
    if (top == -1)
        printf("Stack is empty\n");
    else
        printf("Top element: %d\n", stack[top]);
}

void display()
{
    int i;
    if (top == -1)
    {
        printf("Stack is empty\n");
        return;
    }
    printf("Stack (top to bottom): ");
    for (i = top; i >= 0; i--)
        printf("%d ", stack[i]);
    printf("\n");
}

int main()
{
    int choice, x;
    while (1)
    {
        printf("\n--- STACK USING ARRAY ---\n");
        printf("1. Push\n2. Pop\n3. Peek\n4. Display\n5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            printf("Enter value: ");
            scanf("%d", &x);
            push(x);
            break;
        case 2:
            pop();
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
