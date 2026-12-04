#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data, height;
    struct node *left, *right;
};

struct node *root = NULL;

int height(struct node *n)
{
    if (n == NULL)
        return 0;
    return n->height;
}

int max(int a, int b)
{
    return a > b ? a : b;
}

int getBalance(struct node *n)
{
    if (n == NULL)
        return 0;
    return height(n->left) - height(n->right);
}

struct node *newNode(int x)
{
    struct node *n = (struct node *)malloc(sizeof(struct node));
    n->data = x;
    n->height = 1;
    n->left = n->right = NULL;
    return n;
}

struct node *rightRotate(struct node *y)
{
    struct node *x = y->left;
    struct node *t = x->right;
    x->right = y;
    y->left = t;
    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;
    return x;
}

struct node *leftRotate(struct node *x)
{
    struct node *y = x->right;
    struct node *t = y->left;
    y->left = x;
    x->right = t;
    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;
    return y;
}

/* CREATE */
struct node *insert(struct node *r, int x)
{
    int b;
    if (r == NULL)
        return newNode(x);
    if (x < r->data)
        r->left = insert(r->left, x);
    else if (x > r->data)
        r->right = insert(r->right, x);
    else
    {
        printf("Duplicate value\n");
        return r;
    }
    r->height = 1 + max(height(r->left), height(r->right));
    b = getBalance(r);
    if (b > 1 && x < r->left->data)
        return rightRotate(r);
    if (b < -1 && x > r->right->data)
        return leftRotate(r);
    if (b > 1 && x > r->left->data)
    {
        r->left = leftRotate(r->left);
        return rightRotate(r);
    }
    if (b < -1 && x < r->right->data)
    {
        r->right = rightRotate(r->right);
        return leftRotate(r);
    }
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
    int b;
    if (r == NULL)
        return NULL;
    if (x < r->data)
        r->left = deleteNode(r->left, x);
    else if (x > r->data)
        r->right = deleteNode(r->right, x);
    else
    {
        if (r->left == NULL || r->right == NULL)
        {
            if (r->left != NULL)
                t = r->left;
            else
                t = r->right;
            free(r);
            return t;
        }
        t = minNode(r->right);
        r->data = t->data;
        r->right = deleteNode(r->right, t->data);
    }
    r->height = 1 + max(height(r->left), height(r->right));
    b = getBalance(r);
    if (b > 1 && getBalance(r->left) >= 0)
        return rightRotate(r);
    if (b > 1 && getBalance(r->left) < 0)
    {
        r->left = leftRotate(r->left);
        return rightRotate(r);
    }
    if (b < -1 && getBalance(r->right) <= 0)
        return leftRotate(r);
    if (b < -1 && getBalance(r->right) > 0)
    {
        r->right = rightRotate(r->right);
        return leftRotate(r);
    }
    return r;
}

int main()
{
    int choice, x, y;
    while (1)
    {
        printf("\n--- CRUD ON AVL TREE (RECURSION) ---\n");
        printf("1. Create (Insert)\n2. Read (Display)\n3. Search\n4. Update\n5. Delete\n6. Exit\n");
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
            printf("\nHeight of tree: %d\n", height(root));
            break;
        case 3:
            printf("Enter value: ");
            scanf("%d", &x);
            if (search(root, x) != NULL)
                printf("Found\n");
            else
                printf("Not found\n");
            break;
        case 4:
            printf("Enter old value and new value: ");
            scanf("%d %d", &x, &y);
            if (search(root, x) == NULL)
                printf("Old value not found\n");
            else
            {
                root = deleteNode(root, x);
                root = insert(root, y);
                printf("Updated\n");
            }
            break;
        case 5:
            printf("Enter value to delete: ");
            scanf("%d", &x);
            if (search(root, x) == NULL)
                printf("Value not found\n");
            else
            {
                root = deleteNode(root, x);
                printf("Deleted\n");
            }
            break;
        case 6:
            return 0;
        }
    }
}
