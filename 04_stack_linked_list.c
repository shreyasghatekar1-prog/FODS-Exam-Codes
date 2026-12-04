#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *next;
};

struct node *top = NULL;

void push(int x)
{
    struct node *n = (struct node *)malloc(sizeof(struct node));
    n->data = x;
    n->next = top;
    top = n;
    printf("%d pushed\n", x);
}

void pop()
{
    struct node *t;
    if (top == NULL)
    {
        printf("Stack underflow\n");
        return;
    }
    t = top;
    printf("%d popped\n", t->data);
    top = top->next;
    free(t);
}

void peek()
{
    if (top == NULL)
        printf("Stack is empty\n");
    else
        printf("Top element: %d\n", top->data);
}

void display()
{
    struct node *t = top;
    if (t == NULL)
    {
        printf("Stack is empty\n");
        return;
    }
    printf("Stack (top to bottom): ");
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
        printf("\n--- STACK USING LINKED LIST ---\n");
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
