#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *left, *right;
};

struct node *root = NULL;

struct node *newNode(int x)
{
    struct node *newNode = (struct node *)malloc(sizeof(struct node));
    newNode->data = x;
    newNode->left = NULL; 
    newNode->right = NULL;
    return newNode;
}

/* CREATE */
struct node *insert(struct node *r, int x)
{
    if (r == NULL)
        return newNode(x);
    if (x < r->data)
        r->left = insert(r->left, x);
    else if (x > r->data)
        r->right = insert(r->right, x);
    else
        printf("Duplicate value newNode\n");
    return r;
}

/* READ */
struct node *search(struct node *r, int x)
{
    if (r == NULL || r->data == x)
        return r;
    if (x < r->data)
        return search(r->left, x);
    return search(r->right, x);
}

void inorder(struct node *r)
{
    if (r == NULL)
        return;
    inorder(r->left);
    printf("%d ", r->data);
    inorder(r->right);
}

void preorder(struct node *r)
{
    if (r == NULL)
        return;
    printf("%d ", r->data);
    preorder(r->left);
    preorder(r->right);
}

void postorder(struct node *r)
{
    if (r == NULL)
        return;
    postorder(r->left);
    postorder(r->right);
    printf("%d ", r->data);
}

struct node *minNode(struct node *r)
{
    while (r->left != NULL)
        r = r->left;
    return r;
}

/* DELETE */
struct node *deleteNode(struct node *r, int x)
{
    struct node *t;
    if (r == NULL)
        return NULL;
    if (x < r->data)
        r->left = deleteNode(r->left, x);
    else if (x > r->data)
        r->right = deleteNode(r->right, x);
    else
    {
        if (r->left == NULL)
        {
            t = r->right;
            free(r);
            return t;
        }
        if (r->right == NULL)
        {
            t = r->left;
            free(r);
            return t;
        }
        t = minNode(r->right);
        r->data = t->data;
        r->right = deleteNode(r->right, t->data);
    }
    return r;
}

int main()
{
    int choice, x, y;
    while (1)
    {
        printf("\n--- CRUD ON BST (RECURSION) ---\n");
        printf("1. Create (Insert)\n2. Read (Display)\n3. Search\n4. Update\n5. Delete\n6. Exit\newNode");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            printf("Enter value: ");
            scanf("%d", &x);
            root = insert(root, x);
            break;
        case 2:
            printf("Inorder  : ");
            inorder(root);
            printf("\nPreorder : ");
            preorder(root);
            printf("\nPostorder: ");
            postorder(root);
            printf("\newNode");
            break;
        case 3:
            printf("Enter value: ");
            scanf("%d", &x);
            if (search(root, x) != NULL)
                printf("Found\newNode");
            else
                printf("Not found\newNode");
            break;
        case 4:
            printf("Enter old value and new value: ");
            scanf("%d %d", &x, &y);
            if (search(root, x) == NULL)
                printf("Old value not found\newNode");
            else
            {
                root = deleteNode(root, x);
                root = insert(root, y);
                printf("Updated\newNode");
            }
            break;
        case 5:
            printf("Enter value to delete: ");
            scanf("%d", &x);
            if (search(root, x) == NULL)
                printf("Value not found\newNode");
            else
            {
                root = deleteNode(root, x);
                printf("Deleted\newNode");
            }
            break;
        case 6:
            return 0;
        }
    }
}
