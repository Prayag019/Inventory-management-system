#include <stdio.h>
#include <string.h>
#include "inventory.h"


int loginUser() {
    FILE *fp = fopen(AUTH_FILE, "r");
    if (fp == NULL) {
        printf("\nNo registered users found. Please register first!\n");
        return 0;
    }

    char inputUser[50], inputPass[50];
    char fileUser[50], filePass[50];
    int authenticated = 0;

    printf("\n=== LOGIN SYSTEM ===\n");
    printf("Username: ");
    scanf("%49s", inputUser);
    printf("Password: ");
    scanf("%49s", inputPass);
    clearInputBuffer();

   
    while (fscanf(fp, "%49s %49s\n", fileUser, filePass) == 2) {
        if (strcmp(inputUser, fileUser) == 0 && strcmp(inputPass, filePass) == 0) {
            authenticated = 1;
            break;
        }
    }
    fclose(fp);

    if (authenticated) {
        printf(" Login successful! Access granted.\n");
        return 1;
    } else {
        printf(" Invalid username or password.\n");
        return 0;
    }
}


