# Restaurant Order Management System

## Project Description
A comprehensive menu-driven C program for restaurant order management with predefined Korean food and drink items. Features order tracking, deletion, and bill summary.

## Food Menu
- Hot water soup: 10,000 Won
- Fish: 15,000 Won
- Noodles: 20,000 Won
- Busan's item: 150,000 Won
- Jeju's Kimchi: 25,000 Won

## Drink Menu
- Soju: 2,000 Won
- Makeli: 1,800 Won

## Key Features
- Take new orders from predefined menu
- View all orders with detailed breakdown
- Delete specific orders by ID
- Save orders to file for permanent storage
- Load previously saved orders
- Display final bill summary on exit
- Memory-efficient dynamic allocation

## Advanced C Concepts Used
- Structures (Order, OrderedItem, MenuItem)
- Pointers and dynamic memory allocation (malloc, realloc, free)
- File handling (read/write from text file)
- Modular programming (multiple .c files + header)
- Memory management and cleanup
- Arrays and structured data

## Compilation and Execution

### Compile the program:
```bash

For more details visit:
https://github.com/upendrabudha16/AdvancedC_Project_25013511.git

gcc -o restaurant main.c order.c fileops.c
