#include <stdio.h>

int a[50], n;

/* returns index of key, or -1 if not found */
int linearSearch(int key)
{
    int i;
    for (i = 0; i < n; i++)
        if (a[i] == key)
            return i;
    return -1;
}

/* array must be entered in ascending order */
int binarySearch(int key)
{
    int low = 0, high = n - 1, mid;
    while (low <= high)
    {
        mid = (low + high) / 2;
        if (a[mid] == key)
            return mid;
        else if (key < a[mid])
            high = mid - 1;
        else
            low = mid + 1;
    }
    return -1;
}

int main()
{
    int choice, i, key, pos;
    while (1)
    {
        printf("\n--- SEARCHING ---\n");
        printf("1. Enter array\n2. Linear search\n3. Binary search (sorted array)\n");
        printf("4. Display array\n5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            printf("Enter number of elements: ");
            scanf("%d", &n);
            printf("Enter %d elements (ascending order for binary search): ", n);
            for (i = 0; i < n; i++)
                scanf("%d", &a[i]);
            break;
        case 2:
            printf("Enter element to search: ");
            scanf("%d", &key);
            pos = linearSearch(key);
            if (pos == -1)
                printf("Not found\n");
            else
                printf("Found at index %d\n", pos);
            break;
        case 3:
            printf("Enter element to search: ");
            scanf("%d", &key);
            pos = binarySearch(key);
            if (pos == -1)
                printf("Not found\n");
            else
                printf("Found at index %d\n", pos);
            break;
        case 4:
            printf("Array: ");
            for (i = 0; i < n; i++)
                printf("%d ", a[i]);
            printf("\n");
            break;
        case 5:
            return 0;
        }
    }
}
