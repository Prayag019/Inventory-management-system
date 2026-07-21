#include <stdio.h>
#include <stdlib.h>
#include "inventory.h"

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    int authChoice;
    int isLoggedIn = 0;

    
    while (!isLoggedIn) {
        printf("\n===================================\n");
        printf("   WELCOME TO INVENTORY SYSTEM\n");
        printf("===================================\n");
        printf("1. Login\n");
        printf("2. Exit\n");
        printf("Enter option: ");

        if (scanf("%d", &authChoice) != 1) {
            printf("Invalid selection.\n");
            clearInputBuffer();
            continue;
        }

        switch (authChoice) {
            case 1:
                if (loginUser()) {
                    isLoggedIn = 1; 
                }
                break;
            
            case 2:
                printf("Exiting application.\n");
                exit(0);
            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    
    int choice, searchChoice;
    while (1) {
        printf("\n=== TEXT-BASED INVENTORY SYSTEM ===\n");
        printf("1. Add Product\n");
        printf("2. View Full Stock\n");  
        printf("3. Update Stock\n");
        printf("4. Delete Product\n");
        printf("5. Search Product\n");  
        printf("6. Sell Product\n");
        printf("7. Logout & Exit\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.Enter valid number\n");
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1: 
                addProduct(); 
                break;
            case 2: 
                viewProducts(); 
                break;
            case 3: 
                updateProduct(); 
                break;
            case 4: 
                deleteProduct(); 
                break;
            case 5: 
                search_by_id();
                    break;
                
                 case 6: 
                sellProduct(); 
                break;
            case 7: 
                printf("Logging out. Goodbye!\n"); 
                exit(0);
            default: 
                printf("Invalid choice. Try again.\n");
        }
    }
    return 0;
}



