#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PRODUCTS 100

struct Product
{
    char sku[20];
    char name[100];
    int quantity;
    double price;
};

// Read integer safely
int readInt(char message[])
{
    char line[100];
    int value;

    while (1)
    {
        printf("%s", message);

        if (fgets(line, sizeof(line), stdin) == NULL)
            return -1;

        if (sscanf(line, "%d", &value) == 1)
            return value;

        printf("Invalid input! Enter a number.\n");
    }
}

// Read decimal value safely
double readDouble(char message[])
{
    char line[100];
    double value;

    while (1)
    {
        printf("%s", message);

        if (fgets(line, sizeof(line), stdin) == NULL)
            return -1.0;

        if (sscanf(line, "%lf", &value) == 1)
            return value;

        printf("Invalid input! Enter a valid price.\n");
    }
}

// Read text including spaces
void readString(char message[], char str[], int size)
{
    printf("%s", message);

    if (fgets(str, size, stdin) != NULL)
    {
        str[strcspn(str, "\n")] = '\0';
    }
    else
    {
        str[0] = '\0';
    }
}

// Load products from file
int loadInventory(struct Product products[], int max)
{
    FILE *fp;
    int count = 0;

    fp = fopen("inventory.txt", "r");

    if (fp == NULL)
    {
        printf("No existing inventory file found.\n");
        return 0;
    }

    while (count < max &&
           fscanf(fp, "%19[^|]|%99[^|]|%d|%lf\n",
                  products[count].sku,
                  products[count].name,
                  &products[count].quantity,
                  &products[count].price) == 4)
    {
        if (products[count].quantity < 0 ||
            products[count].price < 0)
            continue;

        count++;
    }

    fclose(fp);

    printf("Inventory loaded successfully!\n");

    return count;
}

// Save products into file
void saveInventory(struct Product products[], int count)
{
    FILE *fp = fopen("inventory.txt", "w");

    if (fp == NULL)
    {
        printf("Error saving inventory!\n");
        return;
    }

    for (int i = 0; i < count; i++)
    {
        fprintf(fp, "%s|%s|%d|%.2lf\n",
                products[i].sku,
                products[i].name,
                products[i].quantity,
                products[i].price);
    }

    fclose(fp);

    printf("Inventory saved successfully!\n");
}

// Find product using SKU
int findProduct(struct Product products[], int count, char sku[])
{
    for (int i = 0; i < count; i++)
    {
        if (strcmp(products[i].sku, sku) == 0)
            return i;
    }

    return -1;
}

// Add new product
int addProduct(struct Product products[], int count)
{
    if (count >= MAX_PRODUCTS)
    {
        printf("Inventory is full!\n");
        return count;
    }

    char sku[20];

    readString("Enter SKU code: ", sku, sizeof(sku));

    if (sku[0] == '\0' || strchr(sku, '|') != NULL)
    {
        printf("Invalid SKU code!\n");
        return count;
    }

    if (findProduct(products, count, sku) != -1)
    {
        printf("Product already exists!\n");
        return count;
    }

    strcpy(products[count].sku, sku);

    readString("Enter product name: ",
               products[count].name,
               sizeof(products[count].name));

    if (products[count].name[0] == '\0' ||
        strchr(products[count].name, '|') != NULL)
    {
        printf("Invalid product name!\n");
        return count;
    }

    products[count].quantity =
        readInt("Enter stock quantity: ");

    products[count].price =
        readDouble("Enter unit price: ");

    if (products[count].quantity < 0 ||
        products[count].price < 0)
    {
        printf("Invalid quantity or price!\n");
        return count;
    }

    count++;

    printf("Product added successfully!\n");

    return count;
}

// Display inventory
void displayInventory(struct Product products[], int count)
{
    if (count == 0)
    {
        printf("\nNo products available.\n");
        return;
    }

    printf("\n--------------- INVENTORY ---------------\n");

    printf("%-12s %-20s %-10s %-12s\n",
           "SKU", "Product", "Quantity", "Price");

    for (int i = 0; i < count; i++)
    {
        printf("%-12s %-20s %-10d Rs.%-10.2lf\n",
               products[i].sku,
               products[i].name,
               products[i].quantity,
               products[i].price);
    }

    printf("-----------------------------------------\n");
}

// Process product sale using structure pointer
void processSale(struct Product *p, int quantity)
{
    if (quantity <= 0)
    {
        printf("Invalid sale quantity!\n");
    }
    else if (p->quantity >= quantity)
    {
        p->quantity -= quantity;

        printf("Sale completed successfully!\n");
        printf("Remaining stock: %d\n", p->quantity);
    }
    else
    {
        printf("Insufficient stock!\n");
    }
}

// Process product restocking using structure pointer
void processRestock(struct Product *p, int quantity)
{
    if (quantity <= 0)
    {
        printf("Invalid restock quantity!\n");
    }
    else if (quantity > 2147483647 - p->quantity)
    {
        printf("Stock quantity limit exceeded!\n");
    }
    else
    {
        p->quantity += quantity;

        printf("Stock updated successfully!\n");
        printf("Available stock: %d\n", p->quantity);
    }
}

// Calculate total inventory value
double calculateTotalValue(struct Product products[], int count)
{
    double total = 0;

    for (int i = 0; i < count; i++)
    {
        total += products[i].quantity * products[i].price;
    }

    return total;
}

// Main function
int main()
{
    struct Product products[MAX_PRODUCTS];

    int count, choice, index, quantity;
    char sku[20];

    count = loadInventory(products, MAX_PRODUCTS);

    while (1)
    {
        printf("\n====== INVENTORY STOCK LEDGER ======\n");
        printf("1. Add Product\n");
        printf("2. Display Inventory\n");
        printf("3. Sell Product\n");
        printf("4. Restock Product\n");
        printf("5. Total Inventory Value\n");
        printf("6. Save and Exit\n");

        choice = readInt("Enter your choice: ");

        switch (choice)
        {
            case 1:
                count = addProduct(products, count);
                saveInventory(products, count);
                break;

            case 2:
                displayInventory(products, count);
                break;

            case 3:
                readString("Enter SKU code: ", sku, sizeof(sku));

                index = findProduct(products, count, sku);

                if (index == -1)
                {
                    printf("Product not found!\n");
                }
                else
                {
                    quantity = readInt("Enter sale quantity: ");

                    processSale(&products[index], quantity);
                    saveInventory(products, count);
                }
                break;

            case 4:
                readString("Enter SKU code: ", sku, sizeof(sku));

                index = findProduct(products, count, sku);

                if (index == -1)
                {
                    printf("Product not found!\n");
                }
                else
                {
                    quantity = readInt("Enter restock quantity: ");

                    processRestock(&products[index], quantity);
                    saveInventory(products, count);
                }
                break;

            case 5:
                printf("Total Inventory Value: Rs. %.2lf\n",
                       calculateTotalValue(products, count));
                break;

            case 6:
                saveInventory(products, count);

                printf("Thank you for using Inventory Stock Ledger!\n");

                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
