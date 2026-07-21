#ifndef INVENTORY_H
#define INVENTORY_H
#define FILE_NAME "inventory.txt"
#define AUTH_FILE "users.txt"

struct Product {
    int id;
    char name[50];
    char category[50];
    int quantity;
    float price;
    
};

void addProduct();
void viewProducts();
void search_by_id();
void search_by_name();
void updateProduct();
void deleteProduct();
void clearInputBuffer();
int loginUser();
void sellProduct();



#endif
