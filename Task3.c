#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LEN 100
#define DESIGN_LEN 50

typedef struct 
{
    int id;
    char name[NAME_LEN];
    char designation[DESIGN_LEN];
    double salary;
} Employee;

void inputEmployees(Employee *arr, int n) 
{
	int i;
    for (i = 0; i < n; ++i)
	 {
        printf("Employee %d:\n", i+1);
        printf("  ID: ");
        scanf("%d", &arr[i].id);
        getchar(); 
        printf("  Name: ");
        fgets(arr[i].name, NAME_LEN, stdin);
        arr[i].name[strcspn(arr[i].name, "\n")] = '\0';
        printf("  Designation: ");
        fgets(arr[i].designation, DESIGN_LEN, stdin);
        arr[i].designation[strcspn(arr[i].designation, "\n")] = '\0';
        printf("  Salary: ");
        scanf("%lf", &arr[i].salary);
        getchar();
    }
}

void displayEmployees(const Employee *arr, int n)
 {
 	int i;
    printf("\n%-8s %-20s %-20s %-10s\n", "ID", "Name", "Designation", "Salary");
    printf("------------------------------------------------------------------------\n");
    for (i = 0; i < n; ++i)
	 {
        printf("%-8d %-20s %-20s %-10.2f\n", arr[i].id, arr[i].name, arr[i].designation, arr[i].salary);
    }
}

void findHighestSalary(const Employee *arr, int n)
 {
 	int i;
    if (n == 0) { printf("No employees.\n"); return; }
    int idx = 0;
    for (i = 1; i < n; ++i) 
	{
        if (arr[i].salary > arr[idx].salary) idx = i;
    }
    printf("\nHighest salary:\n");
    printf("ID: %d, Name: %s, Designation: %s, Salary: %.2f\n",
           arr[idx].id, arr[idx].name, arr[idx].designation, arr[idx].salary);
}

void searchEmployee(const Employee *arr, int n) 
{
    int choice ,i;
    printf("Search by: 1) ID  2) Name\nChoice: ");
    scanf("%d", &choice);
    getchar();
    if (choice == 1) 
	{
        int id;
        printf("Enter ID: ");
        scanf("%d", &id);
        for (i = 0; i < n; ++i)
		 {
            if (arr[i].id == id) 
			{
                printf("Found: ID: %d, Name: %s, Designation: %s, Salary: %.2f\n",
                       arr[i].id, arr[i].name, arr[i].designation, arr[i].salary);
                return;
            }
        }
        printf("No employee with ID %d\n", id);
    } 
	else if (choice == 2)
	 {
        char name[NAME_LEN];
        printf("Enter Name (case-sensitive): ");
        fgets(name, NAME_LEN, stdin); name[strcspn(name, "\n")] = '\0';
        for (i = 0; i < n; ++i) {
            if (strcmp(arr[i].name, name) == 0) {
                printf("Found: ID: %d, Name: %s, Designation: %s, Salary: %.2f\n",
                       arr[i].id, arr[i].name, arr[i].designation, arr[i].salary);
                return;
            }
        }
        printf("No employee named '%s'\n", name);
    } 
	else
	 {
        printf("Invalid choice\n");
    }
}

void applyBonusIfBelowThreshold(Employee *arr, int n, double threshold)
 {
 	int i;
    for (i = 0; i < n; ++i)
	 {
        if (arr[i].salary < threshold) 
		{
            arr[i].salary *= 1.10;
        }
    }
}

int main(void)
 {
    int n;
    printf("Enter number of employees: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid number\n"); return 1;
    }
    getchar();

    Employee *employees = malloc(sizeof(Employee) * n);
    if (!employees) { perror("malloc"); return 1; }

    inputEmployees(employees, n);
    displayEmployees(employees, n);
    findHighestSalary(employees, n);
    searchEmployee(employees, n);

    double threshold = 50000.0;
    applyBonusIfBelowThreshold(employees, n, threshold);
    printf("\nAfter applying 10%% bonus to salaries below %.2f:\n", threshold);
    displayEmployees(employees, n);

    free(employees);
    return 0;
}

