#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "library.dat"

struct Book {
    int id;
    char name[50];
    char author[50];
    int quantity;
};

void addBook() {
    struct Book b;
    FILE *fp = fopen(FILE_NAME, "ab");

    printf("\nEnter Book ID: ");
    scanf("%d", &b.id);

    printf("Enter Book Name: ");
    scanf(" %[^\n]", b.name);

    printf("Enter Author Name: ");
    scanf(" %[^\n]", b.author);

    printf("Enter Quantity: ");
    scanf("%d", &b.quantity);

    fwrite(&b, sizeof(b), 1, fp);
    fclose(fp);

    printf("\nBook Added Successfully!\n");
}

void displayBooks() {
    struct Book b;
    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("\nNo records found.\n");
        return;
    }

    printf("\n--- Library Books ---\n");
    while (fread(&b, sizeof(b), 1, fp)) {
        printf("\nID: %d\nName: %s\nAuthor: %s\nQuantity: %d\n",
               b.id, b.name, b.author, b.quantity);
    }

    fclose(fp);
}

void searchBook() {
    struct Book b;
    int id, found = 0;
    FILE *fp = fopen(FILE_NAME, "rb");

    printf("\nEnter Book ID to search: ");
    scanf("%d", &id);

    while (fread(&b, sizeof(b), 1, fp)) {
        if (b.id == id) {
            printf("\nBook Found!\n");
            printf("Name: %s\nAuthor: %s\nQuantity: %d\n",
                   b.name, b.author, b.quantity);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nBook not found!\n");

    fclose(fp);
}

void issueBook() {
    struct Book b;
    int id, found = 0;
    FILE *fp = fopen(FILE_NAME, "rb+");

    printf("\nEnter Book ID to issue: ");
    scanf("%d", &id);

    while (fread(&b, sizeof(b), 1, fp)) {
        if (b.id == id) {
            if (b.quantity > 0) {
                b.quantity--;
                fseek(fp, -sizeof(b), SEEK_CUR);
                fwrite(&b, sizeof(b), 1, fp);
                printf("\nBook Issued Successfully!\n");
            } else {
                printf("\nBook not available!\n");
            }
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nBook not found!\n");

    fclose(fp);
}

void returnBook() {
    struct Book b;
    int id, found = 0;
    FILE *fp = fopen(FILE_NAME, "rb+");

    printf("\nEnter Book ID to return: ");
    scanf("%d", &id);

    while (fread(&b, sizeof(b), 1, fp)) {
        if (b.id == id) {
            b.quantity++;
            fseek(fp, -sizeof(b), SEEK_CUR);
            fwrite(&b, sizeof(b), 1, fp);
            printf("\nBook Returned Successfully!\n");
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nBook not found!\n");

    fclose(fp);
}

int main() {
    int choice;

    do {
        printf("\n===== Library Management System =====\n");
        printf("1. Add Book\n");
        printf("2. Display Books\n");
        printf("3. Search Book\n");
        printf("4. Issue Book\n");
        printf("5. Return Book\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBook(); break;
            case 4: issueBook(); break;
            case 5: returnBook(); break;
            case 0: printf("\nThank you!\n"); break;
            default: printf("\nInvalid choice!\n");
        }
    } while (choice != 0);

    return 0;
}

