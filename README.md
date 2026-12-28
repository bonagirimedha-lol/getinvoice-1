# c-project-26011csecs0008

## Explanation of C Program: Multi-Rate GST Invoice Generator

### 1. Introduction

In this project i made a C program which calculates GST for items in diffrent tax slabs and prints a invoice. The user can enter up to 100 items with their name, price, quantity and tax rate. The program shows each items tax and total, a tax summary for each slab, and the grand total.

### 2. Header Files

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


- stdio.h: used for input and output fuctions like printf() and fgets().
- stdlib.h: used for exit().
- string.h: used for strchr() and strcspn().

### 3. Constants
#define MAX_ITEMS 100
#define SLABS 4


- MAX_ITEMS is the most items allowed (100).
- SLABS is the number of tax slabs (4).

### 4. Structure


struct TaxedItem {
    char name[35];
    float basePrice;
    int qty;
    float taxRate;
    float taxAmount;
    float grossTotal;
};

- I used a structure so all details of one item stays together.
- name stores up to 34 characters.
- basePrice, qty and taxRate are entered by the user.
- taxAmount and grossTotal are calclated by the program.

### 5. Allowed Tax Slabs


const float slabs[SLABS] = {0, 5, 12, 18};


- Only 0, 5, 12 and 18 percent are allowed.
- const means we cant change these values.

### 6. Reading a Line


/* Reads one full line; exits if input ends */
void readLine(const char *prompt, char *buf, int size) {
    printf("%s", prompt);
    if (fgets(buf, size, stdin) == NULL) {
        printf("\nInput ended.\n");
        exit(1);
    }
    if (strchr(buf, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
    buf[strcspn(buf, "\n")] = '\0';
}


- Prints the question and reads the whole answer with fgets().
- If input ends, the program stops with exit(1).
- If the answer is too long, the extra charcters are thrown away.
- The newline at the end is replaced with '\0'.

### 7. Reading a Valid Number


/* Repeats until a number between min and max is entered */
float readNumber(const char *prompt, float min, float max) {
    char buf[50], extra;
    float value;
    while (1) {
        readLine(prompt, buf, sizeof(buf));
        if (sscanf(buf, "%f %c", &value, &extra) == 1 && value >= min && value <= max)
            return value;
        printf("Invalid value. Enter a number from %.0f to %.0f.\n", min, max);
    }
}


- while (1) keeps asking untill the answer is correct.
- sscanf() checks that the answer is a number with nothing after it.
- The number must be between min and max, so negative values are rejected.

### 8. Reading the Quantity


int readQty(const char *prompt) {
    while (1) {
        float v = readNumber(prompt, 0, 100000);
        if (v == (int)v)
            return (int)v;
        printf("Quantity must be a whole number.\n");
    }
}

- Reads a number from 0 to 100000.
- v == (int)v checks that it is a whole number.

### 9. Finding the Slab


int findSlab(float rate) {
    for (int i = 0; i < SLABS; i++)
        if (slabs[i] == rate)
            return i;
    return -1;
}

- Compares the rate with each slab.
- Returns the slab's position (0 to 3), or -1 if it is not found.

### 10. Reading the Tax Rate


float readRate(void) {
    while (1) {
        float r = readNumber("Tax rate (0, 5, 12, 18): ", 0, 18);
        if (findSlab(r) != -1)
            return r;
        printf("Only 0, 5, 12 or 18 are allowed.\n");
    }
}


- Keeps asking until the rate is one of the four slabs.

### 11. Main Function and Variables


int main(void) {
    struct TaxedItem items[MAX_ITEMS];
    float taxable[SLABS] = {0}, tax[SLABS] = {0};
    float subTotal = 0, totalTax = 0, grandTotal = 0;

    int n = (int)readNumber("Number of items (1-100): ", 1, MAX_ITEMS);


- main() is where the program starts from.
- items stores all the items.
- taxable and tax store the totals for each slab.
- subTotal, totalTax and grandTotal store the bill totals.
- n is the number of items.

### 12. Entering Items and Calculating
    for (int i = 0; i < n; i++) {
        struct TaxedItem *it = &items[i];
        printf("\nItem %d\n", i + 1);

        do {
            readLine("Name: ", it->name, sizeof(it->name));
        } while (it->name[0] == '\0');

        it->basePrice = readNumber("Base price: ", 0, 1000000);
        it->qty = readQty("Quantity: ");
        it->taxRate = readRate();

        float value = it->basePrice * it->qty;
        it->taxAmount = value * (it->taxRate / 100.0);
        it->grossTotal = value + it->taxAmount;

        int s = findSlab(it->taxRate);
        taxable[s] += value;
        tax[s] += it->taxAmount;
        subTotal += value;
        totalTax += it->taxAmount;
        grandTotal += it->grossTotal;
}

- The loop run once for each item.
- it is a pointer to the current item, so it->qty means that item's quantity.
- The do-while loop asks again if the name is empty.
- value is price multiplied by quantity.
- taxAmount is value multiplied by taxRate / 100.
- grossTotal is value plus taxAmount.
- s is the slab position, used to add to that slab's totals.
- The += lines add this item to the overall totals.

### 13. Printing the Invoice
    printf("\n========================= TAX INVOICE =========================\n");
    printf("%-20s %10s %5s %5s %10s %10s\n", "Item", "Price", "Qty", "GST%", "Tax", "Total");
    for (int i = 0; i < n; i++)
        printf("%-20.20s %10.2f %5d %5.0f %10.2f %10.2f\n",
               items[i].name, items[i].basePrice, items[i].qty,
               items[i].taxRate, items[i].taxAmount, items[i].grossTotal);


- First it prints headings and then one row for every item.
- %-20.20s prints the name in 20 spaces, aligned left.
- %10.2f prints a number in 10 spaces with 2 decimals.

### 14. Tax Summary and Totals


    printf("\n---------------- TAX SUMMARY ----------------\n");
    printf("%-8s %15s %15s\n", "Slab", "Taxable Value", "Tax Collected");
    for (int i = 0; i < SLABS; i++)
        printf("%5.0f%%   %15.2f %15.2f\n", slabs[i], taxable[i], tax[i]);

    printf("\nSubtotal    : %.2f\n", subTotal);
    printf("Total tax   : %.2f\n", totalTax);
    printf("Grand total : %.2f\n", grandTotal);
    return 0;
}

- Prints the value and tax collected for each slab.
- %% prints the % sign.
- Prints the subtotal, total tax and grand total.
- return 0 means the program ended sucessfully.

### 15. How to Run


gcc gst_invoice.c -o gst
./gst
