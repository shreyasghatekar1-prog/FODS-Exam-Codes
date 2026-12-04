#include <stdio.h>
#include <stdlib.h>

/* Double threaded BST.
   lthread = 1 -> left pointer is a thread (points to inorder predecessor)
   rthread = 1 -> right pointer is a thread (points to inorder successor) */
struct node
{
    int data;
    struct node *left, *right;
    int lthread, rthread;
};

struct node *root = NULL;

struct node *inSucc(struct node *p)
{
    if (p->rthread == 1)
        return p->right;
    p = p->right;
    while (p->lthread == 0)
        p = p->left;
    return p;
}

struct node *inPred(struct node *p)
{
    if (p->lthread == 1)
        return p->left;
    p = p->left;
    while (p->rthread == 0)
        p = p->right;
    return p;
}

/* CREATE */
void insert(int x)
{
    struct node *ptr = root, *par = NULL, *n;
    while (ptr != NULL)
    {
        if (x == ptr->data)
        {
            printf("Duplicate value\n");
            return;
        }
        par = ptr;
        if (x < ptr->data)
        {
            if (ptr->lthread == 0)
                ptr = ptr->left;
            else
                break;
        }
        else
        {
            if (ptr->rthread == 0)
                ptr = ptr->right;
            else
                break;
        }
    }
    n = (struct node *)malloc(sizeof(struct node));
    n->data = x;
    n->lthread = 1;
    n->rthread = 1;
    if (par == NULL)
    {
        root = n;
        n->left = NULL;
        n->right = NULL;
    }
    else if (x < par->data)
    {
        n->left = par->left;
        n->right = par;
        par->lthread = 0;
        par->left = n;
    }
    else
    {
        n->left = par;
        n->right = par->right;
        par->rthread = 0;
        par->right = n;
    }
}

/* READ */
struct node *search(int x)
{
    struct node *ptr = root;
    while (ptr != NULL)
    {
        if (x == ptr->data)
            return ptr;
        if (x < ptr->data)
        {
            if (ptr->lthread == 0)
                ptr = ptr->left;
            else
                return NULL;
        }
        else
        {
            if (ptr->rthread == 0)
                ptr = ptr->right;
            else
                return NULL;
        }
    }
    return NULL;
}

void inorder()
{
    struct node *ptr = root;
    if (ptr == NULL)
    {
        printf("Tree is empty");
        return;
    }
    while (ptr->lthread == 0)
        ptr = ptr->left;
    while (ptr != NULL)
    {
        printf("%d ", ptr->data);
        ptr = inSucc(ptr);
    }
}

void preorder()
{
    struct node *ptr = root;
    if (ptr == NULL)
    {
        printf("Tree is empty");
        return;
    }
    while (ptr != NULL)
    {
        printf("%d ", ptr->data);
        if (ptr->lthread == 0)
            ptr = ptr->left;
        else if (ptr->rthread == 0)
            ptr = ptr->right;
        else
        {
            while (ptr != NULL && ptr->rthread == 1)
                ptr = ptr->right;
            if (ptr != NULL)
                ptr = ptr->right;
        }
    }
}

/* DELETE helpers */
void caseA(struct node *par, struct node *ptr)
{
    /* leaf node */
    if (par == NULL)
        root = NULL;
    else if (ptr == par->left)
    {
        par->lthread = 1;
        par->left = ptr->left;
    }
    else
    {
        par->rthread = 1;
        par->right = ptr->right;
    }
    free(ptr);
}

void caseB(struct node *par, struct node *ptr)
{
    /* node with one child */
    struct node *child, *s, *p;
    if (ptr->lthread == 0)
        child = ptr->left;
    else
        child = ptr->right;
    if (par == NULL)
        root = child;
    else if (ptr == par->left)
        par->left = child;
    else
        par->right = child;
    s = inSucc(ptr);
    p = inPred(ptr);
    if (ptr->lthread == 0)
        p->right = s;
    else if (ptr->rthread == 0)
        s->left = p;
    free(ptr);
}

void caseC(struct node *ptr)
{
    /* node with two children: replace with inorder successor */
    struct node *parsucc = ptr, *succ = ptr->right;
    while (succ->lthread == 0)
    {
        parsucc = succ;
        succ = succ->left;
    }
    ptr->data = succ->data;
    if (succ->lthread == 1 && succ->rthread == 1)
        caseA(parsucc, succ);
    else
        caseB(parsucc, succ);
}

/* DELETE */
void deleteNode(int x)
{
    struct node *ptr = root, *par = NULL;
    int found = 0;
    while (ptr != NULL)
    {
        if (x == ptr->data)
        {
            found = 1;
            break;
        }
        par = ptr;
        if (x < ptr->data)
        {
            if (ptr->lthread == 0)
                ptr = ptr->left;
            else
                break;
        }
        else
        {
            if (ptr->rthread == 0)
                ptr = ptr->right;
            else
                break;
        }
    }
    if (found == 0)
        printf("Value not found\n");
    else
    {
        if (ptr->lthread == 0 && ptr->rthread == 0)
            caseC(ptr);
        else if (ptr->lthread == 0 || ptr->rthread == 0)
            caseB(par, ptr);
        else
            caseA(par, ptr);
        printf("Deleted\n");
    }
}

int main()
{
    int choice, x, y;
    while (1)
    {
        printf("\n--- CRUD ON THREADED BST ---\n");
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
            printf("Inorder (using threads) : ");
            inorder();
            printf("\nPreorder (using threads): ");
            preorder();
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
