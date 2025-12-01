#include "restaurant.h"

void saveOrdersToFile(Order *orders, int orderCount) {
    FILE *file = fopen(FILENAME, "w");
    if (file == NULL) {
        printf("Error: Could not open file for writing!\n");
        return;
    }
    
    // Write order count first
    fprintf(file, "%d\n", orderCount);
    
    // Write each order
    for (int i = 0; i < orderCount; i++) {
        fprintf(file, "%d %d %.2f\n", 
                orders[i].orderId, 
                orders[i].itemCount, 
                orders[i].totalPrice);
        
        // Write each item in the order
        for (int j = 0; j < orders[i].itemCount; j++) {
            fprintf(file, "%s %.2f %d\n", 
                    orders[i].items[j].itemName, 
                    orders[i].items[j].price,
                    orders[i].items[j].quantity);
        }
    }
    
    fclose(file);
    printf("Orders saved successfully to %s!\n", FILENAME);
}

Order* loadOrdersFromFile(Order *orders, int *orderCount) {
    FILE *file = fopen(FILENAME, "r");
    if (file == NULL) {
        printf("No existing orders file found. Starting fresh.\n");
        return NULL;
    }
    
    // Free existing memory if any
    freeAllMemory(orders, *orderCount);
    
    // Read order count
    fscanf(file, "%d", orderCount);
    if (*orderCount <= 0) {
        fclose(file);
        return NULL;
    }
    
    // Allocate memory for orders
    orders = malloc(*orderCount * sizeof(Order));
    if (orders == NULL) {
        printf("Error: Memory allocation failed!\n");
        fclose(file);
        return NULL;
    }
    
    // Read each order
    for (int i = 0; i < *orderCount; i++) {
        fscanf(file, "%d %d %f\n", 
               &orders[i].orderId, 
               &orders[i].itemCount, 
               &orders[i].totalPrice);
        
        // Allocate memory for items
        orders[i].items = malloc(orders[i].itemCount * sizeof(OrderedItem));
        if (orders[i].items == NULL) {
            printf("Error: Memory allocation for items failed!\n");
            fclose(file);
            return orders;
        }
        
        // Read each item
        for (int j = 0; j < orders[i].itemCount; j++) {
            fscanf(file, " %[^\n]", orders[i].items[j].itemName);
            fscanf(file, "%f", &orders[i].items[j].price);
            fscanf(file, "%d", &orders[i].items[j].quantity);
        }
    }
    
    fclose(file);
    printf("Orders loaded successfully from %s!\n", FILENAME);
    return orders;
}