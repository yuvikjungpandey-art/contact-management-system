
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phone[20];
} Contact;

Contact contacts[MAX_CONTACTS];
int count = 0;

void read_line(char message[], char input[], int size) {
    printf("%s", message);

    if (fgets(input, size, stdin) != NULL) {
        input[strcspn(input, "\n")] = '\0';
    }
}

void save_contacts() {
    FILE *file = fopen("contacts.txt", "w");

    if (file == NULL) {
        printf("Error saving contacts!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s|%s\n",
                contacts[i].name,
                contacts[i].phone);
    }

    fclose(file);
}

void load_contacts() {
    FILE *file = fopen("contacts.txt", "r");
    char line[100];

    if (file == NULL) {
        return;
    }

    while (count < MAX_CONTACTS && fgets(line, sizeof(line), file)) {
        char *separator = strchr(line, '|');

        if (separator != NULL) {
            *separator = '\0';

            strcpy(contacts[count].name, line);
            strcpy(contacts[count].phone, separator + 1);

            contacts[count].phone[
                strcspn(contacts[count].phone, "\n")
            ] = '\0';

            count++;
        }
    }

    fclose(file);
}

void add_contact() {
    if (count >= MAX_CONTACTS) {
        printf("\nContact list is full!\n");
        return;
    }

    read_line("Enter contact name: ",
              contacts[count].name, 50);

    read_line("Enter phone number: ",
              contacts[count].phone, 20);

    if (strlen(contacts[count].name) == 0 ||
        strlen(contacts[count].phone) == 0) {
        printf("Name and phone cannot be empty!\n");
        return;
    }

    count++;
    save_contacts();

    printf("\nContact added successfully!\n");
}

void view_contacts() {
    if (count == 0) {
        printf("\nNo contacts found!\n");
        return;
    }

    printf("\n========== ALL CONTACTS ==========\n");

    for (int i = 0; i < count; i++) {
        printf("\n%d. Name: %s\n", i + 1, contacts[i].name);
        printf("   Phone: %s\n", contacts[i].phone);
    }
}

int same_name(char a[], char b[]) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) !=
            tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }

    return *a == '\0' && *b == '\0';
}

void search_contact() {
    char search_name[50];

    read_line("Enter name to search: ", search_name, 50);

    for (int i = 0; i < count; i++) {
        if (same_name(contacts[i].name, search_name)) {
            printf("\nContact found!\n");
            printf("Name: %s\n", contacts[i].name);
            printf("Phone: %s\n", contacts[i].phone);
            return;
        }
    }

    printf("\nContact not found!\n");
}

void delete_contact() {
    char delete_name[50];

    read_line("Enter name to delete: ", delete_name, 50);

    for (int i = 0; i < count; i++) {
        if (same_name(contacts[i].name, delete_name)) {

            for (int j = i; j < count - 1; j++) {
                contacts[j] = contacts[j + 1];
            }

            count--;
            save_contacts();

            printf("\nContact deleted successfully!\n");
            return;
        }
    }

    printf("\nContact not found!\n");
}

int main() {
    int choice;
    char input[20];

    load_contacts();

    do {
        printf("\n================================\n");
        printf("     CONTACT MANAGEMENT SYSTEM\n");
        printf("================================\n");
        printf("1. Add Contact\n");
        printf("2. View All Contacts\n");
        printf("3. Search Contact\n");
        printf("4. Delete Contact\n");
        printf("5. Exit\n");
        printf("--------------------------------\n");

        read_line("Enter your choice: ", input, sizeof(input));
        choice = atoi(input);

        switch (choice) {
            case 1:
                add_contact();
                break;

            case 2:
                view_contacts();
                break;

            case 3:
                search_contact();
                break;

            case 4:
                delete_contact();
                break;

            case 5:
                printf("\nThank you for using our system!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 5);

    return 0;
}
