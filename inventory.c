
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "inventory.dat"
#define TEMP_FILE "temp.dat"
#define LOW_STOCK_LIMIT 5

struct Product
{
    int id;
    char name[50];
    char category[30];
    int quantity;
    float price;
};

// Function declarations
void addProduct();
void displayProducts();
void searchProduct();
void updateProduct();
void deleteProduct();
void lowStockAlert();
void calculateInventoryValue();

int productExists(int id);

// Check whether product ID already exists
int productExists(int id)
{
    FILE *fp;
    struct Product p;

    fp = fopen(FILE_NAME, "rb");

    if (fp == NULL)
        return 0;

    while (fread(&p, sizeof(struct Product), 1, fp) == 1)
    {
        if (p.id == id)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

// Add a new product
void addProduct()
{
    FILE *fp;
    struct Product p;

    printf("\n========== ADD NEW PRODUCT ==========\n");

    printf("Enter Product ID: ");
    scanf("%d", &p.id);

    if (productExists(p.id))
    {
        printf("\nProduct ID already exists!\n");
        return;
    }

    printf("Enter Product Name: ");
    scanf(" %49[^\n]", p.name);

    printf("Enter Category: ");
    scanf(" %29[^\n]", p.category);

    printf("Enter Quantity: ");
    scanf("%d", &p.quantity);

    printf("Enter Price: ");
    scanf("%f", &p.price);

    if (p.quantity < 0 || p.price < 0)
    {
        printf("\nInvalid quantity or price!\n");
        return;
    }

    fp = fopen(FILE_NAME, "ab");

    if (fp == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    fwrite(&p, sizeof(struct Product), 1, fp);
    fclose(fp);

    printf("\nProduct added successfully!\n");
}

// Display all products
void displayProducts()
{
    FILE *fp;
    struct Product p;
    int count = 0;

    fp = fopen(FILE_NAME, "rb");

    if (fp == NULL)
    {
        printf("\nNo inventory records found!\n");
        return;
    }

    printf("\n================ INVENTORY DETAILS ================\n");

    printf("%-8s %-20s %-15s %-10s %-10s\n",
           "ID", "NAME", "CATEGORY", "QUANTITY", "PRICE");

    printf("----------------------------------------------------\n");

    while (fread(&p, sizeof(struct Product), 1, fp) == 1)
    {
        printf("%-8d %-20s %-15s %-10d Rs.%-8.2f\n",
               p.id, p.name, p.category,
               p.quantity, p.price);

        count++;
    }

    fclose(fp);

    if (count == 0)
        printf("Inventory is empty!\n");
    else
        printf("\nTotal Products: %d\n", count);
}

// Search product by ID
void searchProduct()
{
    FILE *fp;
    struct Product p;
    int id, found = 0;

    printf("\nEnter Product ID to Search: ");
    scanf("%d", &id);

    fp = fopen(FILE_NAME, "rb");

    if (fp == NULL)
    {
        printf("\nInventory file not found!\n");
        return;
    }

    while (fread(&p, sizeof(struct Product), 1, fp) == 1)
    {
        if (p.id == id)
        {
            printf("\nProduct Found!\n");
            printf("Product ID : %d\n", p.id);
            printf("Name       : %s\n", p.name);
            printf("Category   : %s\n", p.category);
            printf("Quantity   : %d\n", p.quantity);
            printf("Price      : Rs. %.2f\n", p.price);

            found = 1;
            break;
        }
    }

    fclose(fp);

    if (!found)
        printf("\nProduct not found!\n");
}

// Update product details
void updateProduct()
{
    FILE *fp, *temp;
    struct Product p;
    int id, found = 0;

    printf("\nEnter Product ID to Update: ");
    scanf("%d", &id);

    fp = fopen(FILE_NAME, "rb");

    if (fp == NULL)
    {
        printf("\nInventory file not found!\n");
        return;
    }

    temp = fopen(TEMP_FILE, "wb");

    if (temp == NULL)
    {
        fclose(fp);
        printf("Unable to create temporary file!\n");
        return;
    }

    while (fread(&p, sizeof(struct Product), 1, fp) == 1)
    {
        if (p.id == id)
        {
            found = 1;

            printf("\nEnter New Product Name: ");
            scanf(" %49[^\n]", p.name);

            printf("Enter New Category: ");
            scanf(" %29[^\n]", p.category);

            printf("Enter New Quantity: ");
            scanf("%d", &p.quantity);

            printf("Enter New Price: ");
            scanf("%f", &p.price);

            if (p.quantity < 0 || p.price < 0)
            {
                printf("\nInvalid values! Update cancelled.\n");
                fclose(fp);
                fclose(temp);
                remove(TEMP_FILE);
                return;
            }
        }

        fwrite(&p, sizeof(struct Product), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    if (found)
    {
        remove(FILE_NAME);

        if (rename(TEMP_FILE, FILE_NAME) == 0)
            printf("\nProduct updated successfully!\n");
        else
            printf("\nError replacing inventory file!\n");
    }
    else
    {
        remove(TEMP_FILE);
        printf("\nProduct not found!\n");
    }
}

// Delete product
void deleteProduct()
{
    FILE *fp, *temp;
    struct Product p;
    int id, found = 0;

    printf("\nEnter Product ID to Delete: ");
    scanf("%d", &id);

    fp = fopen(FILE_NAME, "rb");

    if (fp == NULL)
    {
        printf("\nInventory file not found!\n");
        return;
    }

    temp = fopen(TEMP_FILE, "wb");

    if (temp == NULL)
    {
        fclose(fp);
        printf("Unable to create temporary file!\n");
        return;
    }

    while (fread(&p, sizeof(struct Product), 1, fp) == 1)
    {
        if (p.id == id)
        {
            found = 1;
            continue;
        }

        fwrite(&p, sizeof(struct Product), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    if (found)
    {
        remove(FILE_NAME);

        if (rename(TEMP_FILE, FILE_NAME) == 0)
            printf("\nProduct deleted successfully!\n");
        else
            printf("\nError replacing inventory file!\n");
    }
    else
    {
        remove(TEMP_FILE);
        printf("\nProduct not found!\n");
    }
}

// Display low stock products
void lowStockAlert()
{
    FILE *fp;
    struct Product p;
    int found = 0;

    fp = fopen(FILE_NAME, "rb");

    if (fp == NULL)
    {
        printf("\nInventory file not found!\n");
        return;
    }

    printf("\n========== LOW STOCK ALERT ==========\n");

    while (fread(&p, sizeof(struct Product), 1, fp) == 1)
    {
        if (p.quantity <= LOW_STOCK_LIMIT)
        {
            printf("\nProduct ID : %d", p.id);
            printf("\nName       : %s", p.name);
            printf("\nQuantity   : %d", p.quantity);
            printf("\nStatus     : LOW STOCK!\n");

            found = 1;
        }
    }

    if (!found)
        printf("\nAll products have sufficient stock!\n");

    fclose(fp);
}

// Calculate total inventory value
void calculateInventoryValue()
{
    FILE *fp;
    struct Product p;
    float total = 0;

    fp = fopen(FILE_NAME, "rb");

    if (fp == NULL)
    {
        printf("\nInventory file not found!\n");
        return;
    }

    while (fread(&p, sizeof(struct Product), 1, fp) == 1)
    {
        total += p.quantity * p.price;
    }

    fclose(fp);

    printf("\n========== INVENTORY VALUE ==========\n");
    printf("Total Inventory Value: Rs. %.2f\n", total);
}

// Main function
int main()
{
    int choice;

    do
    {
        printf("\n");
        printf("============================================\n");
        printf("       INVENTORY MANAGEMENT SYSTEM\n");
        printf("============================================\n");

        printf("1. Add New Product\n");
        printf("2. Display All Products\n");
        printf("3. Search Product\n");
        printf("4. Update Product\n");
        printf("5. Delete Product\n");
        printf("6. Low Stock Alert\n");
        printf("7. Calculate Inventory Value\n");
        printf("8. Exit\n");

        printf("============================================\n");

        printf("Enter Your Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addProduct();
                break;

            case 2:
                displayProducts();
                break;

            case 3:
                searchProduct();
                break;

            case 4:
                updateProduct();
                break;

            case 5:
                deleteProduct();
                break;

            case 6:
                lowStockAlert();
                break;

            case 7:
                calculateInventoryValue();
                break;

            case 8:
                printf("\nThank You for Using Inventory Management System!\n");
                break;

            default:
                printf("\nInvalid Choice! Please Try Again.\n");
        }

    } while (choice != 8);

    return 0;
}