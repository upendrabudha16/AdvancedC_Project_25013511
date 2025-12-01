#include "restaurant.h"

void displayMainMenu() {
    printf("=== RESTAURANT ORDER MANAGEMENT SYSTEM ===\n");
    printf("1. Take New Order\n");
    printf("2. View All Orders\n");
    printf("3. Delete Order\n");
    printf("4. Save Orders to File\n");
    printf("5. Load Orders from File\n");
    printf("6. Exit\n");
    printf("==========================================\n");
}

void displayFoodMenu() {
    printf("\n--- FOOD MENU ---\n");
    for (int i = 0; i < foodMenuSize; i++) {
        printf("%d. %s - %.0f Won\n", i+1, foodMenu[i].itemName, foodMenu[i].price);
    }
}

void displayDrinkMenu() {
    printf("\n--- DRINKS MENU ---\n");
    for (int i = 0; i < drinkMenuSize; i++) {
        printf("%d. %s - %.0f Won\n", i+1, drinkMenu[i].itemName, drinkMenu[i].price);
    }
}

int getNextOrderId(Order *orders, int orderCount) {
    int maxId = 0;
    for (int i = 0; i < orderCount; i++) {
        if (orders[i].orderId > maxId) {
            maxId = orders[i].orderId;
        }
    }
    return maxId + 1;
}

Order* takeNewOrder(Order *orders, int *orderCount) {
    int choice, quantity, itemChoice;
    char continueOrder;
    
    printf("\n--- Taking New Order ---\n");
    
    // Reallocate memory for one more order
    Order *newOrders = realloc(orders, (*orderCount + 1) * sizeof(Order));
    if (newOrders == NULL) {
        printf("Error: Memory allocation failed!\n");
        return orders;
    }
    orders = newOrders;
    
    // Initialize the new order
    Order *currentOrder = &orders[*orderCount];
    currentOrder->orderId = getNextOrderId(orders, *orderCount);
    currentOrder->itemCount = 0;
    currentOrder->totalPrice = 0.0;
    currentOrder->items = NULL;
    
    printf("Order ID: %d\n", currentOrder->orderId);
    
    do {
        printf("\nChoose category:\n");
        printf("1. Food Items\n");
        printf("2. Drink Items\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        if (choice == 1) {
            displayFoodMenu();
            printf("Select food item (1-%d): ", foodMenuSize);
            scanf("%d", &itemChoice);
            
            if (itemChoice < 1 || itemChoice > foodMenuSize) {
                printf("Invalid choice!\n");
                continue;
            }
            
            printf("Enter quantity: ");
            scanf("%d", &quantity);
            
            // Add item to order
            OrderedItem *newItems = realloc(currentOrder->items, (currentOrder->itemCount + 1) * sizeof(OrderedItem));
            if (newItems == NULL) {
                printf("Error: Memory allocation failed!\n");
                break;
            }
            currentOrder->items = newItems;
            
            strcpy(currentOrder->items[currentOrder->itemCount].itemName, foodMenu[itemChoice-1].itemName);
            currentOrder->items[currentOrder->itemCount].price = foodMenu[itemChoice-1].price;
            currentOrder->items[currentOrder->itemCount].quantity = quantity;
            
            currentOrder->totalPrice += foodMenu[itemChoice-1].price * quantity;
            currentOrder->itemCount++;
            
            printf("Added %d x %s to order.\n", quantity, foodMenu[itemChoice-1].itemName);
            
        } else if (choice == 2) {
            displayDrinkMenu();
            printf("Select drink item (1-%d): ", drinkMenuSize);
            scanf("%d", &itemChoice);
            
            if (itemChoice < 1 || itemChoice > drinkMenuSize) {
                printf("Invalid choice!\n");
                continue;
            }
            
            printf("Enter quantity: ");
            scanf("%d", &quantity);
            
            // Add item to order
            OrderedItem *newItems = realloc(currentOrder->items, (currentOrder->itemCount + 1) * sizeof(OrderedItem));
            if (newItems == NULL) {
                printf("Error: Memory allocation failed!\n");
                break;
            }
            currentOrder->items = newItems;
            
            strcpy(currentOrder->items[currentOrder->itemCount].itemName, drinkMenu[itemChoice-1].itemName);
            currentOrder->items[currentOrder->itemCount].price = drinkMenu[itemChoice-1].price;
            currentOrder->items[currentOrder->itemCount].quantity = quantity;
            
            currentOrder->totalPrice += drinkMenu[itemChoice-1].price * quantity;
            currentOrder->itemCount++;
            
            printf("Added %d x %s to order.\n", quantity, drinkMenu[itemChoice-1].itemName);
            
        } else {
            printf("Invalid choice!\n");
            continue;
        }
        
        printf("Add more items? (y/n): ");
        scanf(" %c", &continueOrder);
        
    } while (continueOrder == 'y' || continueOrder == 'Y');
    
    (*orderCount)++;
    printf("\nOrder #%d completed! Total: %.0f Won\n", currentOrder->orderId, currentOrder->totalPrice);
    return orders;
}

void viewAllOrders(Order *orders, int orderCount) {
    printf("\n--- All Orders ---\n");
    
    if (orderCount == 0) {
        printf("No orders available.\n");
        return;
    }
    
    for (int i = 0; i < orderCount; i++) {
        printf("\nOrder ID: %d\n", orders[i].orderId);
        printf("Items:\n");
        
        for (int j = 0; j < orders[i].itemCount; j++) {
            printf("  %s - %.0f Won x %d = %.0f Won\n", 
                   orders[i].items[j].itemName, 
                   orders[i].items[j].price,
                   orders[i].items[j].quantity,
                   orders[i].items[j].price * orders[i].items[j].quantity);
        }
        printf("Total: %.0f Won\n", orders[i].totalPrice);
        printf("--------------------\n");
    }
    printf("Total orders: %d\n", orderCount);
}

void deleteOrder(Order *orders, int *orderCount) {
    int orderId, found = -1;
    
    if (*orderCount == 0) {
        printf("No orders to delete.\n");
        return;
    }
    
    printf("\n--- Delete Order ---\n");
    printf("Enter Order ID to delete: ");
    scanf("%d", &orderId);
    
    // Find the order
    for (int i = 0; i < *orderCount; i++) {
        if (orders[i].orderId == orderId) {
            found = i;
            break;
        }
    }
    
    if (found == -1) {
        printf("Order ID %d not found!\n", orderId);
        return;
    }
    
    // Free the memory for items in this order
    free(orders[found].items);
    
    // Shift remaining orders
    for (int i = found; i < *orderCount - 1; i++) {
        orders[i] = orders[i + 1];
    }
    
    (*orderCount)--;
    
    // Reallocate memory
    Order *newOrders = realloc(orders, (*orderCount) * sizeof(Order));
    if (newOrders != NULL || *orderCount == 0) {
        orders = newOrders;
    }
    
    printf("Order ID %d deleted successfully!\n", orderId);
}

void displayBillSummary(Order *orders, int orderCount) {
    float grandTotal = 0.0;
    
    printf("\n=== FINAL BILL SUMMARY ===\n");
    
    if (orderCount == 0) {
        printf("No orders to display.\n");
        return;
    }
    
    for (int i = 0; i < orderCount; i++) {
        printf("Order #%d: %.0f Won\n", orders[i].orderId, orders[i].totalPrice);
        grandTotal += orders[i].totalPrice;
    }
    
    printf("=======================\n");
    printf("GRAND TOTAL: %.0f Won\n", grandTotal);
    printf("=======================\n");
}

void freeAllMemory(Order *orders, int orderCount) {
    if (orders == NULL) return;
    
    for (int i = 0; i < orderCount; i++) {
        if (orders[i].items != NULL) {
            free(orders[i].items);
        }
    }
    free(orders);
}