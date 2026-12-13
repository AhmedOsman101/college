#include <stdio.h>
#include <string.h>

#define MAX_STAFF 100

typedef struct {
  int id;
  char name[50];
  char department[30];
  double amount; // total amount billed
  double paid; // amount paid so far
} Staff;

Staff records[MAX_STAFF];
int count = 0;

int findIndex(int id) {
  for (int i = 0; i < count; i++) {
    if (records[i].id == id) return i;
  }
  return -1;
}

void printRecord(Staff *s) {
  printf(
    "ID: %d | Name: %s | Dept: %s | Amount: %.2f | Paid: %.2f | Due: %.2f\n",
    s->id, s->name, s->department, s->amount, s->paid, s->amount - s->paid
  );
}

void input(const char *prompt, char *str, int length) {
  printf("%s", prompt);
  fgets(str, length, stdin);
  // Find '\n' and replace it with '\0'
  str[strcspn(str, "\n")] = '\0';
}

void addRecord() {
  if (count >= MAX_STAFF) {
    printf("The records array is full.\n");
    return;
  }

  Staff s;
  printf("Enter ID: ");
  scanf("%d", &s.id);
  getchar(); // clear the newline

  if (findIndex(s.id) != -1) {
    printf("A record with ID %d already exists.\n", s.id);
    return;
  }

  input("Enter name: ", s.name, 49);
  input("Enter department: ", s.department, 29);

  printf("Enter total amount: "); scanf("%lf", &s.amount);
  printf("Enter amount paid:  "); scanf("%lf", &s.paid);

  if (s.paid > s.amount) {
    printf("Error: Paid must be less than total amount.\n");
    return;
  }

  // only store when data is valid
  records[count++] = s;
  printf("Record added.\n");
}

void modifyRecord() {
  int id;
  printf("Enter the ID to modify: ");
  scanf("%d", &id);
  getchar(); // clear the newline

  int idx = findIndex(id);
  if (idx == -1) {
    printf("Record not found.\n");
    return;
  }

  Staff s;
  input("Enter new name: ", s.name, 49);
  input("Enter new department: ", s.department, 29);

  printf("Enter new total amount: "); scanf("%lf", &s.amount);
  printf("Enter new amount paid:  "); scanf("%lf", &s.paid);

  if (s.paid > s.amount) {
    printf("Error: Paid must be less than total amount.\n");
    return;
  }

  // only modify when data is valid
  records[idx] = s;
  printf("Record modified.\n");
}

void viewRecords() {
  if (count == 0) {
    printf("No records.\n");
    return;
  }
  for (int i = 0; i < count; i++) printRecord(&records[i]);
}

void viewPayments() {
  if (count == 0) {
    printf("No records.\n");
    return;
  }

  for (int i = 0; i < count; i++)
    printf(
      "ID: %d | Name: %s | Amount: %.2f | Paid: %.2f | Due: %.2f\n",
      records[i].id, records[i].name, records[i].amount,
      records[i].paid, records[i].amount - records[i].paid
    );
}

void searchRecord() {
  int id;
  printf("Enter the ID to search: ");
  scanf("%d", &id);
  getchar(); // clear the newline

  int idx = findIndex(id);
  if (idx == -1) printf("Record not found.\n");
  else printRecord(&records[idx]);
}

void deleteRecord() {
  int id;
  printf("Enter the ID to delete: ");
  scanf("%d", &id);
  getchar(); // clear the newline

  int idx = findIndex(id);
  if (idx == -1) {
    printf("Record not found.\n");
    return;
  }

  // Shift every later record one place left to close the gap.
  for (int i = idx; i < count - 1; i++) records[i] = records[i + 1];
  count--;

  printf("Record deleted.\n");
}

int main(void) {
  int choice;

  do {
    printf("\n=== University Staff Billing System ===\n");
    printf("1. Add new record\n");
    printf("2. View all records\n");
    printf("3. Modify a record\n");
    printf("4. View payment details\n");
    printf("5. Search a record\n");
    printf("6. Delete a record\n");
    printf("0. Exit\n");
    printf("Enter your choice: ");

    if (scanf("%d", &choice) != 1) break;

    switch (choice) {
      case 1: addRecord(); break;
      case 2: viewRecords(); break;
      case 3: modifyRecord(); break;
      case 4: viewPayments(); break;
      case 5: searchRecord(); break;
      case 6: deleteRecord(); break;
      case 0: printf("Goodbye.\n"); break;
      default: printf("Invalid choice.\n");
    }
  } while (choice != 0);

  return 0;
}
