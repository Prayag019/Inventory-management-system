#include <stdio.h>
#include <string.h>
#include "inventory.h"

void deleteProduct() {
    char choice;

    do {
        FILE *fp = fopen(FILE_NAME, "r");
        FILE *temp = fopen("temp.txt", "w");

        if (fp == NULL || temp == NULL) {
            printf("Error opening file!\n");
            if (fp != NULL) fclose(fp);
            if (temp != NULL) fclose(temp);
            return;
        }

        int search_id;
        char line[200];
        struct Product p;
        int found = 0;

        printf("\nEnter Product ID to delete: ");
        if (scanf("%d", &search_id) != 1) {
            printf("Error: Invalid input format. Numeric IDs only.\n");
            clearInputBuffer();
            fclose(fp);
            fclose(temp);
            remove("temp.txt");
            
           
            printf("\nDo you want to try deleting a product again? (y/n): ");
            scanf(" %c", &choice);
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        while (fgets(line, sizeof(line), fp)) {
            
            if (sscanf(line, "%d|%49[^|]|%49[^|]|%d|%f",
                       &p.id, p.name, p.category, &p.quantity, &p.price) != 5) {
                fputs(line, temp);
                continue;
            }

            if (p.id != search_id) {
               
                fprintf(temp, "%d|%s|%s|%d|%.2f\n", p.id, p.name, p.category, p.quantity, p.price);
            } else {
                found = 1; 
            }
        }

        fclose(fp);
        fclose(temp);

        
        if (found == 0) {
            printf("Product with ID %d not found!\n", search_id);
            remove("temp.txt");
        } else {
            remove(FILE_NAME);
            rename("temp.txt", FILE_NAME);
            printf(" Product deleted successfully!\n");
        }

      
        printf("\nDo you want to delete more products? (y/n): ");
        scanf(" %c", &choice);
        clearInputBuffer();

    } while (choice == 'y' || choice == 'Y');

    printf("Returning to Main Menu...\n");
}
