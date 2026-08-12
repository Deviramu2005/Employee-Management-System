#include <stdio.h>
#include <stdlib.h>

struct Employee
{
    int id;
    char name[50];
    float salary;
};

void create()
{
    FILE *fp;
    struct Employee e;

    fp = fopen("employees.dat", "ab");

    printf("Enter ID: ");
    scanf("%d", &e.id);

    printf("Enter Name: ");
    scanf("%49s", e.name);

    printf("Enter Salary: ");
    scanf("%f", &e.salary);

    fwrite(&e, sizeof(e), 1, fp);

    fclose(fp);

    printf("Employee added successfully.\n");
}

void display()
{
    FILE *fp;
    struct Employee e;

    fp = fopen("employees.dat", "rb");

    if (fp == NULL)
    {
        printf("No employee records found.\n");
        return;
    }

    printf("\nID\tName\tSalary\n");

    while (fread(&e, sizeof(e), 1, fp) == 1)
    {
        printf("%d\t%s\t%.2f\n",
               e.id, e.name, e.salary);
    }

    fclose(fp);
}

void update()
{
    FILE *fp;
    struct Employee e;
    int id;
    int found = 0;

    printf("Enter Employee ID to update: ");
    scanf("%d", &id);

    fp = fopen("employees.dat", "rb+");

    if (fp == NULL)
    {
        printf("File not found.\n");
        return;
    }

    while (fread(&e, sizeof(e), 1, fp) == 1)
    {
        if (e.id == id)
        {
            printf("Enter new name: ");
            scanf("%49s", e.name);

            printf("Enter new salary: ");
            scanf("%f", &e.salary);

            fseek(fp, -(long)sizeof(e), SEEK_CUR);

            fwrite(&e, sizeof(e), 1, fp);

            found = 1;
            break;
        }
    }

    fclose(fp);

    if (found)
        printf("Employee updated successfully.\n");
    else
        printf("Employee not found.\n");
}

void delete()
{
    FILE *fp, *temp;
    struct Employee e;
    int id;

    printf("Enter Employee ID to delete: ");
    scanf("%d", &id);

    fp = fopen("employees.dat", "rb");
    temp = fopen("temp.dat", "wb");

    if (fp == NULL)
    {
        printf("File not found.\n");
        return;
    }

    while (fread(&e, sizeof(e), 1, fp) == 1)
    {
        if (e.id != id)
            fwrite(&e, sizeof(e), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove("employees.dat");
    rename("temp.dat", "employees.dat");

    printf("Delete operation completed.\n");
}

int main()
{
    int choice;

    while (1)
    {
        printf("\n--- Employee Management System ---\n");
        printf("1. Create\n");
        printf("2. Read\n");
        printf("3. Update\n");
        printf("4. Delete\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                create();
                break;

            case 2:
                display();
                break;

            case 3:
                update();
                break;

            case 4:
                delete();
                break;

            case 5:
                exit(0);

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}

