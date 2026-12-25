# Inventory Management System

## 1. Project Overview

The **Inventory Management System** is a simple console-based application developed using the C programming language. It helps users maintain product details such as product ID, product name, quantity, and price.

The program allows users to add new products, view all available products, search for a product using its ID, and calculate the total stock value. Product records are stored in a file so that the information is available even after the program is closed.

This project is designed with simple logic and basic C programming concepts, making it suitable for beginners.

## 2. Objectives

- To create a simple system for storing product details.
- To add and display product records.
- To search for a product using its ID.
- To calculate the total value of available stock.
- To understand structures and file handling in C.
- To store data permanently using a file.

## 3. Technologies Used

| Technology | Purpose |
|---|---|
| C Programming | Developing the application |
| Visual Studio Code | Writing and editing the code |
| GCC Compiler | Compiling the C program |
| Windows | Running the application |
| File Handling | Saving and retrieving product records |

## 4. C Concepts Used

- **Structure (`struct`)** – Groups product details such as ID, name, quantity, and price.
- **Variables and Data Types** – Store product information.
- **Functions** – Organize program operations.
- **Loops (`do-while`, `while`)** – Repeat the menu and read product records.
- **Conditional Statements (`if`, `switch`)** – Select the required operation.
- **File Handling (`fopen`, `fwrite`, `fread`, `fclose`)** – Save and retrieve product records.
- **Arrays / Character Strings** – Store product names.

## 5. Main Features

1. **Add Product** – Enter a product ID, name, quantity, and price. The details are saved in a file.
2. **View Products** – Display all product records stored in the file.
3. **Search Product** – Find a product by entering its ID.
4. **Total Stock Value** – Calculate the total value of all products using quantity × price.
5. **Exit** – Close the application.

## 6. Project File Structure

```text
Inventory-Management-System/
│
├── inventory.c       # Main C source code
├── inventory.dat     # Product data file (created by the program)
└── README.md         # Project documentation
```

**Note:** `inventory.dat` is created automatically when the program saves the first product. Do not delete it if you want to keep your saved records.

## 7. How to Compile and Run

### Requirements

- Visual Studio Code
- GCC compiler
- C/C++ extension for VS Code (recommended)

### Steps

1. Open the project folder in Visual Studio Code.
2. Create or open the file named `inventory.c`.
3. Paste the project source code into the file.
4. Save the file using **Ctrl + S**.
5. Open the VS Code terminal: **Terminal → New Terminal**.
6. Compile the program:

```bash
gcc inventory.c -o inventory.exe
```

7. Run the program in PowerShell:

```powershell
.\inventory.exe
```

If you are using Command Prompt, run:

```cmd
inventory.exe
```

## 8. Sample Output

The following is an example of how the menu may appear:

```text
===== INVENTORY MANAGEMENT SYSTEM =====

1. Add Product
2. View Products
3. Search Product
4. Total Stock Value
5. Exit

Enter your choice: 1

Enter Product ID: 101
Enter Product Name: Notebook
Enter Quantity: 10
Enter Price: 50

Product added successfully!
```

Example menu for viewing records:

```text
Enter your choice: 2

----- PRODUCT DETAILS -----
Product ID: 101
Product Name: Notebook
Quantity: 10
Price: 50.00
```

Example total stock value:

```text
Enter your choice: 4

Total Stock Value: 500.00
```

*Sample output is illustrative. The exact wording and layout may differ depending on the source code.*

## 9. Working Principle

1. The program displays a menu of available operations.
2. The user selects an operation.
3. To add a product, the program collects the product details and writes them to `inventory.dat`.
4. To view products, the program reads the saved records from the file and displays them.
5. To search, the program compares the entered product ID with the IDs in the stored records.
6. To calculate stock value, the program adds the value of each product (`quantity × price`).
7. The user can choose Exit to close the program.

## 10. Advantages

- Simple and easy-to-use menu.
- Product details are stored permanently in a file.
- Easy product search using an ID.
- Helps calculate the total value of available stock.
- Demonstrates important C programming concepts.

## 11. Limitations

- This is a basic learning project and does not include a graphical user interface.
- The basic version does not include product update or delete operations.
- Product data is stored locally in a file.
- It is intended for small demonstrations, not large commercial inventories.

## 12. Future Enhancements

- Update existing product details.
- Delete a product record.
- Check for duplicate product IDs.
- Display low-stock alerts.
- Add a password-based login.
- Generate a simple stock report.

## 13. Conclusion

The Inventory Management System demonstrates how C programming can be used to manage basic product information. By using structures and file handling, the application stores and retrieves product records efficiently. This project provides practical experience with menu-driven programming, loops, conditional statements, structures, and file operations.

---

## Project Details

- **Project Title:** Inventory Management System
- **Programming Language:** C
- **Project Type:** Console-Based Application
- **Main Concepts:** Structures and File Handling
- **Compiler:** GCC
- **Editor:** Visual Studio Code
