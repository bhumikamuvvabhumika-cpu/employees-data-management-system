#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct employee {
    int id;
    char name[50];
    int age;
    char field[50];
    float salary;
};

// Add guest record
void addEmployee() {
    FILE *fp = fopen("job.txt", "a");
    struct employee g;

    printf("\nEnter ID Number : ");
    scanf("%d", &g.id);
    printf("Enter Name  : ");
    scanf("%s", g.name);
    printf("Enter age : ");
    scanf("%d", &g.age);
    printf("enter your job field:");
    scanf("%s",g.field);
    printf("Enter salary : ");
    scanf("%f", &g.salary);
  

    fprintf(fp,"%d %s %d %s %f \n",g.id,g.name,g.age,g.field,g.salary);
    fclose(fp);

    printf("\n✅ employee Record Added Successfully!\n");
}

// Display all guest records
void displayEmployee() {
    FILE *fp = fopen("job.txt", "r");
    struct employee g;

    if (!fp) {
        printf("\n❌ No Records Found!\n");
        return;
    }

    printf("\n----- Guest Records -----\n");
    while (fscanf(fp,"%d %s %d %s %f",&g.id,g.name,&g.age,g.field,&g.salary)==5) {
        printf("id No : %d\n", g.id);
        printf("Name    : %s\n", g.name);
        printf("age    : %d\n", g.age);
        printf("job :%s\n",g.field);
        printf("salary   : %f\n", g.salary);
      
        printf("--------------------------\n");
    }
    fclose(fp);
}

// Search guest by room number
void searchEmployee() {
    FILE *fp = fopen("job.txt", "r");
    if (!fp) {
        printf("\n❌ No Records Found!\n");
        return;
    }
    int Id, found = 0;
    struct employee g;
    printf("\nEnter id Number to Search: ");
    scanf("%d", &Id); 
    while (fscanf(fp,"%d %s %d %s %f",&g.id,g.name,&g.age,g.field,&g.salary)==5) {
        if (g.id== Id) {
            printf("\n✅ record Found!\n");
            printf("id : %d\n", g.id);
            printf("Name    : %s\n", g.name);
            printf("age   : %d\n", g.age);
            printf("job  :%s\n",g.field);
            printf("salary   : %f\n", g.salary);
            
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\n❌ employee Not Found!\n");

    fclose(fp);
}

// Update guest record
void updateEmployee() {
    FILE *fp = fopen("job.txt", "r");
    FILE *fp2 = fopen("temp.txt", "w");
    struct employee g;
    int Id, found = 0;

    printf("\nEnter id Number to Update: ");
    scanf("%d", &Id);

    while (fscanf(fp,"%d %s %d %s %f",&g.id,g.name,&g.age,g.field,&g.salary)==5) {
        if (g.id == Id) {
            found = 1;
            printf("\nEnter Name  : ");
            scanf("%s", g.name);
            printf("Enter age : ");
            scanf("%d", &g.age);
            printf("enter job:");
            scanf("%s",g.field);
            printf("Enter salary : ");
            scanf("%f", &g.salary);
            
        }
        fprintf(fp2,"%d %s %d %s %f",g.id,g.name,g.age,g.field,g.salary);
    }

    fclose(fp);
    fclose(fp2);

    remove("job.txt");
    rename("temp.txt", "job.txt");

    if (found)
        printf("\n✅ employee Record Updated Successfully!\n");
    else
        printf("\n❌ employee Not Found!\n");
}

// Delete guest record
void deleteEmployee() {
    FILE *fp = fopen("job.txt", "r");
    FILE *fp2 = fopen("temp.txt", "w");
    struct employee g;
    int Id, found = 0;

    printf("\nEnter id Number to Delete: ");
    scanf("%d", &Id);

    while (fscanf(fp,"%d %s %d %s %f",&g.id,g.name,&g.age,g.field,&g.salary)==5) {
        if (g.id != Id)
            fprintf(fp2,"%d %s %d %s %f",g.id,g.name,g.age,g.field,g.salary);
        else
            found = 1;
    }

    fclose(fp);
    fclose(fp2);

    remove("job.txt");
    rename("temp.txt", "job.txt");

    if (found)
        printf("\n✅ employee Record Deleted Successfully!\n");
    else
        printf("\n❌ employee Not Found!\n");
}

int main() {
    int choice;

    while (1) {
        printf("\n=========== employee System ===========\n");
        printf("1. Add employee\n");
        printf("2. Display employees\n");
        printf("3. Search employee\n");
        printf("4. Update employee\n");
        printf("5. Delete employee\n");
        printf("6. Exit\n");
        printf("Enter Your Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addEmployee(); break;
            case 2: displayEmployee(); break;
            case 3: searchEmployee(); break;
            case 4: updateEmployee(); break;
            case 5: deleteEmployee(); break;
            case 6: exit(0);
            default: printf("\n❌ Invalid Choice! Try Again.\n");
        }
    }
    return 0;
}
