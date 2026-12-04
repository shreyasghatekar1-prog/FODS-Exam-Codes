#include <stdio.h>
#include <stdlib.h>

struct Student
{
    int rollNo;
    char name[50];
    float marks;
};

void createRecord()
{
    struct Student s;
    FILE *fp;

    fp = fopen("student.dat", "ab");

    printf("Enter Roll Number: ");
    scanf("%d", &s.rollNo);

    printf("Enter Name: ");
    scanf("%49s", s.name);

    printf("Enter Marks: ");
    scanf("%f", &s.marks);

    fwrite(&s, sizeof(s), 1, fp);

    fclose(fp);

    printf("Record Added Successfully!\n");
}

void readRecord()
{
    struct Student s;
    FILE *fp;

    fp = fopen("student.dat", "rb");

    if (fp == NULL)
    {
        printf("File Not Found!\n");
        return;
    }

    printf("\nRoll No\tName\tMarks\n");

    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        printf("%d\t%s\t%.2f\n", s.rollNo, s.name, s.marks);
    }

    fclose(fp);
}

void updateRecord()
{
    struct Student s;
    FILE *fp;
    int roll, found = 0;

    fp = fopen("student.dat", "rb+");

    if (fp == NULL)
    {
        printf("File Not Found!\n");
        return;
    }

    printf("Enter Roll Number To Update: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        if (s.rollNo == roll)
        {
            printf("Enter New Name: ");
            scanf("%49s", s.name);

            printf("Enter New Marks: ");
            scanf("%f", &s.marks);

            fseek(fp, -sizeof(s), SEEK_CUR);

            fwrite(&s, sizeof(s), 1, fp);

            found = 1;
            break;
        }
    }

    fclose(fp);

    if (found)
        printf("Record Updated Successfully!\n");
    else
        printf("Record Not Found!\n");
}

void deleteRecord()
{
    struct Student s;
    FILE *fp, *temp;
    int roll, found = 0;

    fp = fopen("student.dat", "rb");
    temp = fopen("temp.dat", "wb");

    if (fp == NULL || temp == NULL)
    {
        printf("File Not Found!\n");

        if (fp != NULL)
            fclose(fp);

        if (temp != NULL)
            fclose(temp);

        return;
    }

    printf("Enter Roll Number To Delete: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(s), 1, fp) == 1)
    {
        if (s.rollNo == roll)
        {
            found = 1;
        }
        else
        {
            fwrite(&s, sizeof(s), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("student.dat");
    rename("temp.dat", "student.dat");

    if (found)
        printf("Record Deleted Successfully!\n");
    else
        printf("Record Not Found!\n");
}

int main()
{
    int choice;

    do
    {
        printf("\n========== MENU ==========\n");
        printf("1. Create Record\n");
        printf("2. Read Records\n");
        printf("3. Update Record\n");
        printf("4. Delete Record\n");
        printf("5. Exit\n");

        printf("Enter Your Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            createRecord();
            break;

        case 2:
            readRecord();
            break;

        case 3:
            updateRecord();
            break;

        case 4:
            deleteRecord();
            break;

        case 5:
            printf("Exiting Program...\n");
            break;

        default:
            printf("Invalid Choice!\n");
        }

    } while (choice != 5);

    return 0;
}