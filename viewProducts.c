#include <stdio.h>
#include "inventory.h"

void viewProducts() {
    FILE *fp = fopen(FILE_NAME, "r");
    if (fp == NULL) {
        printf("\n No stock file found. Add products first to generate inventory!\n");
        return;
    }

    struct Product p;
    int recordCount = 0;
    

    printf("\n====================================================================================\n");
    printf("%-10s %-25s %-25s %-12s %-10s\n", "ID", "Product Name", "Category", "Quantity", "Price");
    printf("====================================================================================\n");

    
    while (fscanf(fp, "%d|%49[^|]|%49[^|]|%d|%f\n", &p.id, p.name, p.category, &p.quantity, &p.price) == 5) {

        printf("%-10d %-25s %-25s %-12d $%-9.2f\n", p.id, p.name, p.category, p.quantity, p.price);
        recordCount++;
    }

    printf("====================================================================================\n");
    
    fclose(fp);

    if (recordCount == 0) {
        printf("The inventory is currently empty.\n");
    } else {
        printf("Total unique items in stock: %d\n", recordCount);
    }
}
