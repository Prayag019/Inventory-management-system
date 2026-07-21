#include <stdio.h>
#include <string.h>
#include "inventory.h"


#define LOW_STOCK_THRESHOLD 20

void search_by_id() {
    char choice;

    
    do {
        FILE *fp = fopen(FILE_NAME, "r");
        if (fp == NULL) {
            printf("File not found! Add products first.\n");
            return;
        }

        int search_id;
        char line[200];
        struct Product p;
        int found = 0;

        printf("\n--- SEARCH PRODUCT BY ID ---\n");
        printf("Enter Product ID to search: ");
        if (scanf("%d", &search_id) != 1) {
            printf(" Error: Invalid input format. Numeric IDs only.\n");
            clearInputBuffer();
            fclose(fp);
            
           
            printf("\nDo you want to try searching again? (y/n): ");
            scanf(" %c", &choice);
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        while (fgets(line, sizeof(line), fp)) {
            if (sscanf(line, "%d|%49[^|]|%49[^|]|%d|%f",
                       &p.id, p.name, p.category, &p.quantity, &p.price) != 5) {
                continue;
            }

            if (p.id == search_id) {
                printf("\n===================================\n");
                printf("          PRODUCT FOUND            \n");
                printf("===================================\n");
                printf("ID:       %d\n", p.id);
                printf("Name:     %s\n", p.name);
                printf("Category: %s\n", p.category);
                printf("Quantity: %d units\n", p.quantity);
                printf("Price:    $%.2f\n", p.price);
                printf("===================================\n");

             
                if (p.quantity < LOW_STOCK_THRESHOLD) {
                    printf("  LOW STOCK WARNING (Fewer than %d units left)!\n", LOW_STOCK_THRESHOLD);
                    printf(" ACTION REQUIRED: Reorder stock immediately.\n");
                    printf("===================================\n");
                } else {
                    printf(" Status: Stock level sufficient.\n");
                    printf("===================================\n");
                }

                found = 1;
                break; 
            }
        }

        fclose(fp);

        if (!found) {
            printf(" Product with ID %d not found!\n", search_id);
        }

        printf("\nDo you want to search for another product? (y/n): ");
        scanf(" %c", &choice);
        clearInputBuffer();

    } while (choice == 'y' || choice == 'Y');

    printf("Returning to Main Menu...\n");
}
