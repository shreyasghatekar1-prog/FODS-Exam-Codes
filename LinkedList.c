#include <stdio.h>
#include <stdlib.h>

struct Student
{
    int rollNo;
    char name[50];
    float marks;
    struct Student *next;
};

struct Student *head = NULL;

void insertStudent()
{
    struct Student *newNode, *temp;

    newNode = (struct Student *)malloc(sizeof(struct Student));

    printf("Enter Roll Number: ");
    scanf("%d", &newNode->rollNo);

    printf("Enter Name: ");
    scanf("%49s", newNode->name);

    printf("Enter Marks: ");
    scanf("%f", &newNode->marks);

    newNode->next = NULL;

    if (head == NULL)
    {
        head = newNode;
    }
    else
    {
        temp = head;

        while (temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = newNode;
    }

    printf("Student Added Successfully!\n");
}

void displayStudents()
{
    struct Student *temp;

    if (head == NULL)
    {
        printf("Linked List is Empty!\n");
        return;
    }

    temp = head;

    printf("\nRoll No\tName\tMarks\n");

    while (temp != NULL)
    {
        printf("%d\t%s\t%.2f\n",
               temp->rollNo, temp->name, temp->marks);

        temp = temp->next;
    }
}

int main()
{
    int choice;

    do
    {
        printf("\n========== MENU ==========\n");
        printf("1. Insert Student\n");
        printf("2. Display Students\n");
        printf("3. Exit\n");

        printf("Enter Your Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            insertStudent();
            break;

        case 2:
            displayStudents();
            break;

        case 3:
            printf("Exiting Program...\n");
            break;

        default:
            printf("Invalid Choice!\n");
        }

    } while (choice != 3);

    return 0;
}