#include <stdio.h>
#include <string.h>
#include <stdlib.h>

char productNames[100][100];
int productQuantities[100];
float productPrices[100];
int totalProducts = 0;


void saveInventory() {
    FILE *file = fopen("inventory.csv", "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n\n");
        return;
    }

    fprintf(file, "Product Name,Quantity,Price\n");

    for (int i = 0; i < totalProducts; i++) {
        fprintf(file, "%s,%d,%.2f\n", productNames[i], productQuantities[i], productPrices[i]);
    }

    fclose(file);
    printf("Inventory saved to inventory.csv\n\n");
}

void addProduct() {
    char name[100];
    int quantity;
    float price;
    int found = 0;

    printf("Enter product name: ");
    fgets(name, sizeof(name), stdin);
    int len = strlen(name);
    if (len > 0 && name[len - 1] == '\n') {
        name[len - 1] = '\0';
    }

    printf("Enter quantity: ");
    scanf("%d", &quantity);
    getchar();  // clear newline from input buffer

    printf("Enter price per unit: ");
    scanf("%f", &price);
    getchar();  // clear newline

    for (int i = 0; i < totalProducts; i++) {
        if (strcmp(productNames[i], name) == 0) {
            productQuantities[i] += quantity;
            found = 1;
            break;
        }
    }

    if (!found) {
        strcpy(productNames[totalProducts], name);
        productQuantities[totalProducts] = quantity;
        productPrices[totalProducts] = price;
        totalProducts++;
    }

    printf("Product '%s' added successfully!\n\n", name);
}

void viewInventory() {
    if (totalProducts == 0) {
        printf("Inventory is empty.\n\n");
        return;
    }

    printf("Current Inventory:\n");
    printf("Name\t\tQuantity\tPrice\n");

    for (int i = 0; i < totalProducts; i++) {
        printf("%s\t\t%d\t\t$%.2f\n", productNames[i], productQuantities[i], productPrices[i]);
    }

    printf("\n");
}

void searchProduct() {
    char name[100];
    int found = 0;

    printf("Enter product name to search: ");
    fgets(name, sizeof(name), stdin);
    int len = strlen(name);
    if (len > 0 && name[len - 1] == '\n') {
        name[len - 1] = '\0';
    }

    for (int i = 0; i < totalProducts; i++) {
        if (strcmp(productNames[i], name) == 0) {
            printf("%s: Quantity=%d, Price=$%.2f\n\n", productNames[i], productQuantities[i], productPrices[i]);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Product not found!\n\n");
    }
}

void updateProduct() {
    char name[100];
    int quantity;
    int found = 0;

    printf("Enter product name to update: ");
    fgets(name, sizeof(name), stdin);
    int len = strlen(name);
    if (len > 0 && name[len - 1] == '\n') {
        name[len - 1] = '\0';
    }

    for (int i = 0; i < totalProducts; i++) {
        if (strcmp(productNames[i], name) == 0) {
            printf("Enter new quantity: ");
            scanf("%d", &quantity);
            getchar();  // clear newline
            productQuantities[i] = quantity;
            printf("Updated %s stock to %d\n\n", name, quantity);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Product not found!\n\n");
    }
}

void deleteProduct() {
    char name[100];
    int found = 0;

    printf("Enter product name to delete: ");
    fgets(name, sizeof(name), stdin);
    int len = strlen(name);
    if (len > 0 && name[len - 1] == '\n') {
        name[len - 1] = '\0';
    }

    for (int i = 0; i < totalProducts; i++) {
        if (strcmp(productNames[i], name) == 0) {
            for (int j = i; j < totalProducts - 1; j++) {
                strcpy(productNames[j], productNames[j + 1]);
                productQuantities[j] = productQuantities[j + 1];
                productPrices[j] = productPrices[j + 1];
            }
            totalProducts--;
            printf("Deleted '%s' from inventory\n\n", name);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Product not found!\n\n");
    }
}



int main() {
    char choice[10];

    while (1) {
        printf("\nInventory Management System\n");
        printf("1. Add Product\n");
        printf("2. View Inventory\n");
        printf("3. Search Product\n");
        printf("4. Update Stock\n");
        printf("5. Delete Product\n");
        printf("6. Save & Exit\n");
        printf("Enter your choice: ");

        fgets(choice, sizeof(choice), stdin);
        int len = strlen(choice);
        if (len > 0 && choice[len - 1] == '\n') {
            choice[len - 1] = '\0';
        }

        if (strcmp(choice, "1") == 0) {
            addProduct();
        } else if (strcmp(choice, "2") == 0) {
            viewInventory();
        } else if (strcmp(choice, "3") == 0) {
            searchProduct();
        } else if (strcmp(choice, "4") == 0) {
            updateProduct();
        } else if (strcmp(choice, "5") == 0) {
            deleteProduct();
        } else if (strcmp(choice, "6") == 0) {
            saveInventory();
            printf("Exiting program...\n");
            break;
        } else {
            printf("Invalid choice! Please try again.\n\n");
        }
    }

    return 0;
}
