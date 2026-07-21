#include <stdio.h>
#include <string.h>
#include "inventory.h"

void sellProduct() {
    char choice;

    do {
        FILE *fp = fopen(FILE_NAME, "r");
        FILE *temp = fopen("temp.txt", "w");

        if (fp == NULL || temp == NULL) {
            printf("Error opening database files!\n");
            if (fp != NULL) fclose(fp);
            if (temp != NULL) fclose(temp);
            return;
        }

        int search_id, sell_qty;
        char line[200];
        struct Product p;
        int found = 0;

        printf("\n--- PROCESS PRODUCT SALE ---\n");
        printf("Enter Product ID to sell: ");
        if (scanf("%d", &search_id) != 1) {
            printf(" Error: Invalid input format. Numeric IDs only.\n");
            clearInputBuffer();
            fclose(fp);
            fclose(temp);
            remove("temp.txt");
            
            printf("\nDo you want to try processing a sale again? (y/n): ");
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

            if (p.id == search_id) {
                found = 1;
                printf("\n Item Located: %s (%s)\n", p.name, p.category);
                printf("Available Stock: %d units | Unit Price: $%.2f\n", p.quantity, p.price);
                
                printf("Enter quantity to sell: ");
                if (scanf("%d", &sell_qty) != 1 || sell_qty <= 0) {
                    printf(" Error: Invalid quantity entered. Sale aborted.\n");
                    clearInputBuffer();
                    // Copy original line to temp unchanged because the sale input was bad
                    fprintf(temp, "%d|%s|%s|%d|%.2f\n", p.id, p.name, p.category, p.quantity, p.price);
                    continue;
                }
                clearInputBuffer();

                // Check for stock shortages
                if (sell_qty > p.quantity) {
                    printf(" Transaction Denied: Insufficient stock level! (Short by %d units)\n", (sell_qty - p.quantity));
                    fprintf(temp, "%d|%s|%s|%d|%.2f\n", p.id, p.name, p.category, p.quantity, p.price);
                } else {
                    
                    p.quantity -= sell_qty;
                    float total_bill = sell_qty * p.price;
                    
                    printf("\n===================================\n");
                    printf("         TRANSACTION RECEIPT       \n");
                    printf("===================================\n");
                    printf("Product:    %s\n", p.name);
                    printf("Qty Sold:   %d units\n", sell_qty);
                    printf("Total Bill: $%.2f\n", total_bill);
                    printf("===================================\n");
                    printf(" Sale finalized and inventory level adjusted.\n");

                   
                    fprintf(temp, "%d|%s|%s|%d|%.2f\n", p.id, p.name, p.category, p.quantity, p.price);
                }
            } else {
              
                fprintf(temp, "%d|%s|%s|%d|%.2f\n", p.id, p.name, p.category, p.quantity, p.price);
            }
        }

        fclose(fp);
        fclose(temp);

        if (found == 0) {
            printf(" Product ID %d not found in database!\n", search_id);
            remove("temp.txt");
        } else {
            remove(FILE_NAME);
            rename("temp.txt", FILE_NAME);
        }

     
        printf("\nDo you want to process another sale? (y/n): ");
        scanf(" %c", &choice);
        clearInputBuffer();

    } while (choice == 'y' || choice == 'Y');

    printf("Returning to Main Menu...\n");
}
