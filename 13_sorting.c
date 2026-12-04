#include <stdio.h>

int a[50], n;

void display(int b[], int n)
{
    int i;
    for (i = 0; i < n; i++)
        printf("%d ", b[i]);
    printf("\n");
}

void copyArray(int b[])
{
    int i;
    for (i = 0; i < n; i++)
        b[i] = a[i];
}

void bubbleSort(int b[], int n)
{
    int i, j, t;
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - i - 1; j++)
            if (b[j] > b[j + 1])
            {
                t = b[j];
                b[j] = b[j + 1];
                b[j + 1] = t;
            }
}

void selectionSort(int b[], int n)
{
    int i, j, min, t;
    for (i = 0; i < n - 1; i++)
    {
        min = i;
        for (j = i + 1; j < n; j++)
            if (b[j] < b[min])
                min = j;
        t = b[i];
        b[i] = b[min];
        b[min] = t;
    }
}

void insertionSort(int b[], int n)
{
    int i, j, key;
    for (i = 1; i < n; i++)
    {
        key = b[i];
        j = i - 1;
        while (j >= 0 && b[j] > key)
        {
            b[j + 1] = b[j];
            j--;
        }
        b[j + 1] = key;
    }
}



int partition(int b[], int low, int high)
{
    int pivot = b[high], i = low - 1, j, t;
    for (j = low; j < high; j++)
        if (b[j] < pivot)
        {
            i++;
            t = b[i];
            b[i] = b[j];
            b[j] = t;
        }
    t = b[i + 1];
    b[i + 1] = b[high];
    b[high] = t;
    return i + 1;
}

void quickSort(int b[], int low, int high)
{
    int p;
    if (low < high)
    {
        p = partition(b, low, high);
        quickSort(b, low, p - 1);
        quickSort(b, p + 1, high);
    }
}

int main()
{
    int choice, i, c[50];
    while (1)
    {
        printf("\n--- SORTING ---\n");
        printf("1. Enter array\n2. Bubble sort\n3. Quick sort\n");
        printf("4. Insertion sort\n5. Selection sort\n6. Display original array\n7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        if (choice >= 2 && choice <= 6)
            copyArray(c);
        switch (choice)
        {
        case 1:
            printf("Enter number of elements: ");
            scanf("%d", &n);
            printf("Enter %d elements: ", n);
            for (i = 0; i < n; i++)
                scanf("%d", &a[i]);
            break;
        case 2:
            bubbleSort(c, n);
            printf("Bubble sort : ");
            display(c, n);
            break;
        case 3:
            quickSort(c, 0, n - 1);
            printf("Quick sort  : ");
            display(c, n);
            break;
        case 4:
            insertionSort(c, n);
            printf("Insertion sort: ");
            display(c, n);
            break;
        case 5:
            selectionSort(c, n);
            printf("Selection sort: ");
            display(c, n);
            break;
        case 6:
            printf("Array: ");
            display(a, n);
            break;
        case 7:
            return 0;
        }
    }
}
