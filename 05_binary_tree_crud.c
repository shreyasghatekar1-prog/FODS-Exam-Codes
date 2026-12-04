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

/* CREATE: insert at the first vacant position (level order) */
void insert(int x)
{
    struct node *queue[100], *temp;
    int front = 0, rear = 0;
    struct node *n = newNode(x);
    if (root == NULL)
    {
        root = n;
        return;
    }
    queue[rear++] = root;
    while (front < rear)
    {
        temp = queue[front++];   //dequeue
        if (temp->left == NULL)
        {
            temp->left = n;
            return;
        }
        queue[rear++] = temp->left;     //enqueue
        
        if (temp->right == NULL)
        {
            temp->right = n;
            return;
        }
        queue[rear++] = temp->right;    //enqueue
    }
}

/* READ */
void inorder(struct node *rear)
{
    if (rear == NULL)
        return;
    inorder(rear->left);
    printf("%d ", rear->data);
    inorder(rear->right);
}

void preorder(struct node *rear)
{
    if (rear == NULL)
        return;
    printf("%d ", rear->data);
    preorder(rear->left);
    preorder(rear->right);
}

void postorder(struct node *rear)
{
    if (rear == NULL)
        return;
    postorder(rear->left);
    postorder(rear->right);
    printf("%d ", rear->data);
}

void levelorder()
{
    struct node *queue[100], *temp;
    int front = 0, rear = 0;
    if (root == NULL)
        return;
    queue[rear++] = root;
    while (front < rear)
    {
        temp = queue[front++];
        printf("%d ", temp->data);
        if (temp->left)
            queue[rear++] = temp->left;
        if (temp->right)
            queue[rear++] = temp->right;
    }
}

struct node *search(struct node *rear, int x)
{
    struct node *temp;
    if (rear == NULL)
        return NULL;
    if (rear->data == x)
        return rear;
    temp = search(rear->left, x);
    if (temp != NULL)
        return temp;
    return search(rear->right, x);
}

/* UPDATE */
void update(int oldVal, int newVal)
{
    struct node *n = search(root, oldVal);
    if (n == NULL)
        printf("Value not found\n");
    else
    {
        n->data = newVal;
        printf("Updated\n");
    }
}

/* DELETE: copy the last node's data into the node to delete,
   then remove the last node (deepest, rightmost) */
void deleteNode(int key)
{
    struct node *queue[100], *temp, *keyNode = NULL, *last = NULL, *parent = NULL;
    int front = 0, rear = 0;
    if (root == NULL)
    {
        printf("Tree is empty\n");
        return;
    }

    //if bt has only root
    if (root->left == NULL && root->right == NULL)
    {
        if (root->data == key)
        {
            free(root);
            root = NULL;
            printf("Deleted\n");
        }
        else
            printf("Value not found\n");
        return;
    }

    queue[rear++] = root;
    while (front < rear)
    {
        temp = queue[front++];
        if (temp->data == key)
            keyNode = temp;
        if (temp->left != NULL)
        {
            parent = temp;
            last = temp->left;
            queue[rear++] = temp->left;
        }
        if (temp->right != NULL)
        {
            parent = temp;
            last = temp->right;
            queue[rear++] = temp->right;
        }
    }
    if (keyNode == NULL)
    {
        printf("Value not found\n");
        return;
    }
    keyNode->data = last->data;
    if (parent->right == last)
        parent->right = NULL;
    else
        parent->left = NULL;
    free(last);
    printf("Deleted\n");
}

int main()
{
    int choice, x, y;
    while (1)
    {
        printf("\n--- CRUD ON BINARY TREE ---\n");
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
            printf("Inorder   : ");
            inorder(root);
            printf("\nPreorder  : ");
            preorder(root);
            printf("\nPostorder : ");
            postorder(root);
            printf("\nLevelorder: ");
            levelorder();
            printf("\n");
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
            update(x, y);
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
