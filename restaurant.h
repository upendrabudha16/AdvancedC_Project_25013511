#ifndef RESTAURANT_H
#define RESTAURANT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEM_NAME 50
#define FILENAME "orders.txt"
#define MAX_ORDERS 100

// Predefined menu items
typedef struct {
    char itemName[MAX_ITEM_NAME];
    float price;
    int category; // 1 for food, 2 for drinks
} MenuItem;

// Structure for ordered items
typedef struct {
    char itemName[MAX_ITEM_NAME];
    float price;
    int quantity;
} OrderedItem;

// Structure for an entire order
typedef struct {
    OrderedItem *items;     // Dynamic array of ordered items
    int itemCount;          // Number of items in this order
    float totalPrice;       // Calculated total
    int orderId;            // Unique order ID
} Order;

// Global variables for menu
extern MenuItem foodMenu[];
extern MenuItem drinkMenu[];
extern int foodMenuSize;
extern int drinkMenuSize;

// Function declarations
void displayMainMenu();
void displayFoodMenu();
void displayDrinkMenu();
Order* takeNewOrder(Order *orders, int *orderCount);
void viewAllOrders(Order *orders, int orderCount);
void deleteOrder(Order *orders, int *orderCount);
void saveOrdersToFile(Order *orders, int orderCount);
Order* loadOrdersFromFile(Order *orders, int *orderCount);
void freeAllMemory(Order *orders, int orderCount);
void displayBillSummary(Order *orders, int orderCount);
int getNextOrderId(Order *orders, int orderCount);

#endif