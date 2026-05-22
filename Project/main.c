#include <stdio.h>
#include <stdlib.h>

#define MAXSIZE 100

void addBook(int bins[], double prices[], int *size);
void removeBook(int bins[], double prices[], int *size);
void searchForBook(int bins[], double prices[], int size);
void uploadDataFile(int bins[], double prices[], int *size);
void updateDataFile(int bins[], double prices[], int size);
void printBooks(int bins[], double prices[], int size);

int main()
{
    int bins[MAXSIZE];
    double prices[MAXSIZE];
    int size = 0;
    int decision;

    printf("Welcome To My BookStore Management System\n\n");

    uploadDataFile(bins, prices, &size);

    do
    {
        printf("\nPlease select an operation (1-5):\n");
        printf("1- Add a Book\n");
        printf("2- Remove a Book\n");
        printf("3- Search for a Book\n");
        printf("4- Display Books\n");
        printf("5- Save & Exit\n");
        printf("Your choice: ");

        if (scanf("%d", &decision) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n');
            continue;
        }

        while (getchar() != '\n');

        switch (decision)
        {
        case 1:
            addBook(bins, prices, &size);
            break;
        case 2:
            removeBook(bins, prices, &size);
            break;
        case 3:
            searchForBook(bins, prices, size);
            break;
        case 4:
            printBooks(bins, prices, size);
            break;
        case 5:
            updateDataFile(bins, prices, size);
            printf("Exiting the program. Goodbye!\n");
            break;
        default:
            printf("Invalid option. Please select between 1 and 5.\n");
        }

    } while (decision != 5);

    return 0;
}

void uploadDataFile(int bins[], double prices[], int *size)
{
    FILE *file = fopen("books.txt", "r");
    if (file == NULL)
    {
        // First run — books.txt doesn't exist yet, start with empty store
        printf("No existing data file found. Starting with an empty bookstore.\n");
        *size = 0;
        return;
    }

    *size = 0;
    while (fscanf(file, "%d %lf", &bins[*size], &prices[*size]) == 2)
    {
        (*size)++;
        if (*size >= MAXSIZE)
            break;
    }

    fclose(file);
    printf("Loaded %d book(s) from data file.\n", *size);
}

void updateDataFile(int bins[], double prices[], int size)
{
    FILE *file = fopen("books.txt", "w");
    if (file == NULL)
    {
        printf("Error: Could not open file for writing.\n");
        return;
    }

    for (int i = 0; i < size; i++)
        fprintf(file, "%d %lf\n", bins[i], prices[i]);

    fclose(file);
    printf("Data has been saved to file.\n");
}

void addBook(int bins[], double prices[], int *size)
{
    if (*size >= MAXSIZE)
    {
        printf("Library is currently full.\n");
        return;
    }

    int bin;
    double price;

    printf("Enter 4-digit bin number: ");
    if (scanf("%d", &bin) != 1)
    {
        printf("Invalid input.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    if (bin < 1000 || bin > 9999)
    {
        printf("Invalid bin number. Must be a 4-digit number (1000-9999).\n");
        return;
    }

    // Check for duplicate bin number
    for (int i = 0; i < *size; i++)
    {
        if (bins[i] == bin)
        {
            printf("A book with bin number %d already exists.\n", bin);
            return;
        }
    }

    printf("Enter book price: ");
    if (scanf("%lf", &price) != 1)
    {
        printf("Invalid input.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    if (price <= 0)
    {
        printf("Invalid price. Price must be greater than zero.\n");
        return;
    }

    bins[*size] = bin;
    prices[*size] = price;
    (*size)++;
    printf("Book added successfully.\n");
}

void removeBook(int bins[], double prices[], int *size)
{
    int bin;
    printf("Enter bin number to remove: ");
    if (scanf("%d", &bin) != 1)
    {
        printf("Invalid input.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    for (int i = 0; i < *size; i++)
    {
        if (bins[i] == bin)
        {
            for (int j = i; j < *size - 1; j++)
            {
                bins[j] = bins[j + 1];
                prices[j] = prices[j + 1];
            }
            (*size)--;
            printf("Book with bin %d has been removed.\n", bin);
            return;
        }
    }

    printf("Book with bin %d was not found.\n", bin);
}

void searchForBook(int bins[], double prices[], int size)
{
    int bin;
    printf("Enter bin number to search for: ");
    if (scanf("%d", &bin) != 1)
    {
        printf("Invalid input.\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    for (int i = 0; i < size; i++)
    {
        if (bins[i] == bin)
        {
            printf("Book found — Bin: %d, Price: $%.2f\n", bins[i], prices[i]);
            return;
        }
    }
    printf("Book with bin number %d was not found.\n", bin);
}

void printBooks(int bins[], double prices[], int size)
{
    if (size == 0)
    {
        printf("No books in the store.\n");
        return;
    }

    printf("\n--- The BookStore (%d book(s)) ---\n", size);
    for (int i = 0; i < size; i++)
        printf("Bin: %d    Price: $%.2f\n", bins[i], prices[i]);
    printf("----------------------------------\n");
}
