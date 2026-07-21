#include <stdio.h>
#include <string.h>
#include "inventory.h"

void addProduct() {
    char choice;
    do{
    
    FILE *fp = fopen(FILE_NAME, "a");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    struct Product p;
    printf("\nEnter Product ID: ");
    scanf("%d", &p.id);
    clearInputBuffer();

    printf("Enter Product Name: ");
    fgets(p.name, sizeof(p.name), stdin);
    p.name[strcspn(p.name, "\n")] = '\0';

    
    printf("Enter Product Category: ");
    fgets(p.category, sizeof(p.category), stdin);
    p.category[strcspn(p.category, "\n")] = '\0';

    printf("Enter Quantity: ");
    scanf("%d", &p.quantity);
    printf("Enter Price: ");
    scanf("%f", &p.price);
    clearInputBuffer();
    fprintf(fp,"%d|%s|%s|%d|%.2f\n", p.id,p.name, p.category, p.quantity, p.price);
    
    fclose(fp);
    printf("Product added successfully!\n");
    printf("\nDo you want to add more products? (y/n): ");
        scanf(" %c", &choice); 
        clearInputBuffer();
            } while (choice == 'y' || choice == 'Y'); 
    
    printf("Returning to Main Menu...\n");

}
