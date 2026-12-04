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
    struct node *n = (struct node *)malloc(sizeof(struct node));
    n->data = x;
    n->left = n->right = NULL;
    return n;
}

/* CREATE */
void insert(int x)
{
    struct node *n, *cur = root, *par = NULL;
    while (cur != NULL)
    {
        par = cur;
        if (x < cur->data)
            cur = cur->left;
        else if (x > cur->data)
            cur = cur->right;
        else
        {
            printf("Duplicate value\n");
            return;
        }
    }
    n = newNode(x);
    if (par == NULL)
        root = n;
    else if (x < par->data)
        par->left = n;
    else
        par->right = n;
}

/* READ */
struct node *search(int x)
{
    struct node *cur = root;
    while (cur != NULL && cur->data != x)
    {
        if (x < cur->data)
            cur = cur->left;
        else
            cur = cur->right;
    }
    return cur;
}

void inorder()
{
    struct node *st[100], *cur = root;
    int top = -1;
    while (cur != NULL || top != -1)
    {
        while (cur != NULL)
        {
            st[++top] = cur;
            cur = cur->left;
        }
        cur = st[top--];
        printf("%d ", cur->data);
        cur = cur->right;
    }
}

void preorder()
{
    struct node *st[100], *cur;
    int top = -1;
    if (root == NULL)
        return;
    st[++top] = root;
    while (top != -1)
    {
        cur = st[top--];
        printf("%d ", cur->data);
        if (cur->right)
            st[++top] = cur->right;
        if (cur->left)
            st[++top] = cur->left;
    }
}

void postorder()
{
    struct node *s1[100], *s2[100], *cur;
    int t1 = -1, t2 = -1;
    if (root == NULL)
        return;
    s1[++t1] = root;
    while (t1 != -1)
    {
        cur = s1[t1--];
        s2[++t2] = cur;
        if (cur->left)
            s1[++t1] = cur->left;
        if (cur->right)
            s1[++t1] = cur->right;
    }
    while (t2 != -1)
        printf("%d ", s2[t2--]->data);
}

/* DELETE */
void deleteNode(int x)
{
    struct node *cur = root, *par = NULL, *s, *sp, *child;
    while (cur != NULL && cur->data != x)
    {
        par = cur;
        if (x < cur->data)
            cur = cur->left;
        else
            cur = cur->right;
    }
    if (cur == NULL)
    {
        printf("Value not found\n");
        return;
    }
    if (cur->left != NULL && cur->right != NULL)
    {
        /* two children: copy inorder successor, then delete the successor */
        sp = cur;
        s = cur->right;
        while (s->left != NULL)
        {
            sp = s;
            s = s->left;
        }
        cur->data = s->data;
        par = sp;
        cur = s;
    }
    if (cur->left != NULL)
        child = cur->left;
    else
        child = cur->right;
    if (par == NULL)
        root = child;
    else if (par->left == cur)
        par->left = child;
    else
        par->right = child;
    free(cur);
    printf("Deleted\n");
}

int main()
{
    int choice, x, y;
    while (1)
    {
        printf("\n--- CRUD ON BST (ITERATION) ---\n");
        printf("1. Create (Insert)\n2. Read (Display)\n3. Search\n4. Update\n5. Delete\n6. Exit\n");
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
            printf("Inorder  : ");
            inorder();
            printf("\nPreorder : ");
            preorder();
            printf("\nPostorder: ");
            postorder();
            printf("\n");
            break;
        case 3:
            printf("Enter value: ");
            scanf("%d", &x);
            if (search(x) != NULL)
                printf("Found\n");
            else
                printf("Not found\n");
            break;
        case 4:
            printf("Enter old value and new value: ");
            scanf("%d %d", &x, &y);
            if (search(x) == NULL)
                printf("Old value not found\n");
            else
            {
                deleteNode(x);
                insert(y);
                printf("Updated\n");
            }
            break;
        case 5:
            printf("Enter value to delete: ");
            scanf("%d", &x);
            deleteNode(x);
            break;
        case 6:
            return 0;
        }
    }
}
