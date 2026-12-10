#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <errno.h>
#define MAX 100
#define DATA "employees.dat"

typedef struct {
    int id;
    char name[80], department[60];
    double basic;
} Employee;
Employee employees[MAX];
int count = 0;

void input(const char *prompt, char *s, int n) {
    printf("%s", prompt);
    if (!fgets(s, n, stdin)) exit(0);
    if (strchr(s, '\n')) s[strcspn(s, "\n")] = 0;
    else { int c; while ((c = getchar()) != '\n' && c != EOF) {} }
}
int number(const char *prompt, int min, int max) {
    char s[100], extra; int x;
    for (;;) {
        input(prompt, s, sizeof s);
        if (sscanf(s, "%d %c", &x, &extra) == 1 && x >= min && x <= max) return x;
        puts("Invalid number. Try again.");
    }
}
double salary(void) {
    char s[100], extra; double x;
    for (;;) {
        input("Monthly basic salary (INR): ", s, sizeof s);
        if (sscanf(s, "%lf %c", &x, &extra) == 1 && isfinite(x) && x >= 0 && x <= 1e9) return x;
        puts("Invalid salary.");
    }
}
int save(void) {
    FILE *fp = fopen("employees.tmp", "wb");
    if (!fp) return 0;
    int ok = fwrite(employees, sizeof(Employee), count, fp) == (size_t)count;
    if (fclose(fp) != 0) ok = 0;
    if (ok && rename("employees.tmp", DATA) == 0) return 1;
    remove("employees.tmp"); return 0;
}
void load(void) {
    FILE *fp = fopen(DATA, "rb");
    if (!fp) { if (errno != ENOENT) { perror(DATA); exit(1); } return; }
    count = (int)fread(employees, sizeof(Employee), MAX, fp);
    if (ferror(fp) || fgetc(fp) != EOF) { puts("Invalid data file."); fclose(fp); exit(1); }
    fclose(fp);
}
int findEmployee(int id) {
    for (int i = 0; i < count; i++)
        if (employees[i].id == id) return i;
    return -1;
}
double netPay(Employee e) { return e.basic + 0.20 * e.basic - 0.10 * e.basic; }
void show(Employee e) {
    printf("%d | %s | %s | Basic: %.2f | Net: %.2f\n", e.id, e.name, e.department, e.basic, netPay(e));
}
void details(Employee *e) {
    do { input("Name: ", e->name, sizeof e->name); } while (!e->name[0]);
    do { input("Department: ", e->department, sizeof e->department); } while (!e->department[0]);
    e->basic = salary();
}
void addEmployee(void) {
    if (count == MAX) { puts("Storage full."); return; }
    int id = number("Employee ID: ", 1, 1000000000);
    if (findEmployee(id) != -1) { puts("Duplicate ID."); return; }
    Employee e = {0}; e.id = id; details(&e);
    employees[count++] = e;
    if (!save()) { count--; puts("Save failed; addition cancelled."); return; }
    puts("Employee added.");
}
void displayEmployees(void) {
    if (!count) puts("No employees.");
    for (int i = 0; i < count; i++) show(employees[i]);
}
int selectEmployee(void) {
    int i = findEmployee(number("Employee ID: ", 1, 1000000000));
    if (i == -1) puts("Employee not found.");
    return i;
}
void searchEmployee(void) { int i = selectEmployee(); if (i != -1) show(employees[i]); }
void updateEmployee(void) {
    int i = selectEmployee(); if (i == -1) return;
    Employee old = employees[i], updated = old; details(&updated);
    employees[i] = updated;
    if (!save()) { employees[i] = old; puts("Save failed; update cancelled."); return; }
    puts("Employee updated.");
}
void deleteEmployee(void) {
    int i = selectEmployee(); if (i == -1) return;
    Employee old = employees[i];
    for (int j = i; j < count - 1; j++) employees[j] = employees[j+1];
    count--;
    if (!save()) {
        for (int j = count; j > i; j--) employees[j] = employees[j-1];
        employees[i] = old; count++; puts("Save failed; deletion cancelled."); return;
    }
    puts("Employee deleted.");
}
void payroll(void) {
    double total = 0;
    for (int i = 0; i < count; i++) { show(employees[i]); total += netPay(employees[i]); }
    printf("Employees: %d | Total monthly net payroll: INR %.2f\n", count, total);
}
int main(void) {
    load();
    int choice;
    do {
        puts("\n=== EMPLOYEE MANAGEMENT SYSTEM ===\n1. Add\n2. Display\n3. Search\n4. Update\n5. Delete\n6. Payroll report\n7. Exit");
        choice = number("Choice: ", 1, 7);
        switch (choice) {
            case 1: addEmployee(); break;
            case 2: displayEmployees(); break;
            case 3: searchEmployee(); break;
            case 4: updateEmployee(); break;
            case 5: deleteEmployee(); break;
            case 6: payroll(); break;
            case 7: puts("Goodbye!"); break;
        }
    } while (choice != 7);
    return 0;
}
