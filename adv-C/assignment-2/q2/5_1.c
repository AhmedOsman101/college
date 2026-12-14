#include <stdio.h>
#include <string.h>

#define MAX_STAFF 100
#define RATE 0.10

typedef struct {
    char name[50];
    char phone[20];
    double usage;
    double amount;
} Staff;

Staff records[MAX_STAFF];
int count = 0;

/* ---------- helpers ---------- */

int findIndex(char phone[]) {
    for (int i = 0; i < count; i++) {
        if (strcmp(records[i].phone, phone) == 0)
            return i;
    }
    return -1;
}

void printRecord(const Staff *s) {
    printf(
        "Name: %s | Phone: %s | Usage: %.2f | Amount: %.2f\n",
        s->name, s->phone, s->usage, s->amount
    );
}

/* ---------- menu operations ---------- */

void addRecord(void) {
    if (count >= MAX_STAFF) {
        printf("The records array is full.\n");
        return;
    }

    Staff s;

    printf("Enter name: ");
    scanf(" %49[^\n]", s.name);

    printf("Enter phone number: ");
    scanf("%19s", s.phone);

    if (findIndex(s.phone) != -1) {
        printf("A record with this phone number already exists.\n");
        return;
    }

    printf("Enter usage (in minutes): ");
    scanf("%lf", &s.usage);

    s.amount = s.usage * RATE;

    records[count++] = s;

    printf("Record added successfully!\n");
}

void viewRecords(void) {
    if (count == 0) {
        printf("No records.\n");
        return;
    }

    for (int i = 0; i < count; i++)
        printRecord(&records[i]);
}

void modifyRecord(void) {
    char phone[20];

    printf("Enter phone number to modify: ");
    scanf("%19s", phone);

    int i = findIndex(phone);

    if (i == -1) {
        printf("Record not found.\n");
        return;
    }

    printf("Enter new name: ");
    scanf(" %49[^\n]", records[i].name);

    printf("Enter new usage (in minutes): ");
    scanf("%lf", &records[i].usage);

    records[i].amount = records[i].usage * RATE;

    printf("Record modified successfully.\n");
}

void viewPayment(void) {
    char phone[20];

    printf("Enter phone number to search: ");
    scanf("%19s", phone);

    int i = findIndex(phone);

    if (i == -1)
        printf("Record not found.\n");
    else
        printRecord(&records[i]);
}

void deleteRecord(void) {
    char phone[20];

    printf("Enter phone number to delete: ");
    scanf("%19s", phone);

    int i = findIndex(phone);

    if (i == -1) {
        printf("Record not found.\n");
        return;
    }

    /* Shift every later record one place left. */
    for (int j = i; j < count - 1; j++)
        records[j] = records[j + 1];

    count--;

    printf("Record deleted successfully.\n");
}

/* ---------- main ---------- */

int main(void) {
    int choice;

    do {
        printf("\n===== University Staff Billing System =====\n");
        printf("1. Add New Record\n");
        printf("2. View List of Records\n");
        printf("3. Modify Record\n");
        printf("4. View Payment\n");
        printf("5. Delete Record\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
            break;

        switch (choice) {
            case 1:
                addRecord();
                break;

            case 2:
                viewRecords();
                break;

            case 3:
                modifyRecord();
                break;

            case 4:
                viewPayment();
                break;

            case 5:
                deleteRecord();
                break;

            case 6:
                printf("Goodbye.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 6);

    return 0;
}
