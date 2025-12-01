#include "restaurant.h"

// Predefined menu items
MenuItem foodMenu[] = {
    {"Hot water soup", 10000, 1},
    {"Fish", 15000, 1},
    {"Noodles", 20000, 1},
    {"Busan's item", 150000, 1},
    {"Jeju's Kimchi", 25000, 1}
};

MenuItem drinkMenu[] = {
    {"Soju", 2000, 2},
    {"Makeli", 1800, 2}
};

int foodMenuSize = 5;
int drinkMenuSize = 2;

int main() {
    Order *orders = NULL;           // Dynamic array of orders
    int orderCount = 0;            // Number of orders
    int choice;
    
    // Load existing orders from file at startup
    orders = loadOrdersFromFile(orders, &orderCount);
    if (orders != NULL && orderCount > 0) {
        printf("Loaded %d existing orders from file.\n\n", orderCount);
    }
    
    do {
        displayMainMenu();
        printf("Enter your choice (1-6): ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                orders = takeNewOrder(orders, &orderCount);
                break;
            case 2:
                viewAllOrders(orders, orderCount);
                break;
            case 3:
                deleteOrder(orders, &orderCount);
                break;
            case 4:
                saveOrdersToFile(orders, orderCount);
                break;
            case 5:
                orders = loadOrdersFromFile(orders, &orderCount);
                break;
            case 6:
                printf("Thank you for using Restaurant Management System!\n");
                break;
            default:
                printf("Invalid choice! Please enter 1-6.\n");
        }
        printf("\n");
    } while(choice != 6);
    
    // Display final bill summary before exit
    displayBillSummary(orders, orderCount);
    
    // Free all dynamically allocated memory before exit
    freeAllMemory(orders, orderCount);
    printf("Memory cleaned up. Goodbye!\n");
    
    return 0;
}