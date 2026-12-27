#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define SLABS 4

struct TaxedItem {
    char name[35];
    float basePrice;
    int qty;
    float taxRate;
    float taxAmount;
    float grossTotal;
};

const float slabs[SLABS] = {0, 5, 12, 18};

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

int readQty(const char *prompt) {
    while (1) {
        float v = readNumber(prompt, 0, 100000);
        if (v == (int)v)
            return (int)v;
        printf("Quantity must be a whole number.\n");
    }
}

int findSlab(float rate) {
    for (int i = 0; i < SLABS; i++)
        if (slabs[i] == rate)
            return i;
    return -1;
}

float readRate(void) {
    while (1) {
        float r = readNumber("Tax rate (0, 5, 12, 18): ", 0, 18);
        if (findSlab(r) != -1)
            return r;
        printf("Only 0, 5, 12 or 18 are allowed.\n");
    }
}

int main(void) {
    struct TaxedItem items[MAX_ITEMS];
    float taxable[SLABS] = {0}, tax[SLABS] = {0};
    float subTotal = 0, totalTax = 0, grandTotal = 0;

    int n = (int)readNumber("Number of items (1-100): ", 1, MAX_ITEMS);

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

    printf("\n========================= TAX INVOICE =========================\n");
    printf("%-20s %10s %5s %5s %10s %10s\n", "Item", "Price", "Qty", "GST%", "Tax", "Total");
    for (int i = 0; i < n; i++)
        printf("%-20.20s %10.2f %5d %5.0f %10.2f %10.2f\n",
               items[i].name, items[i].basePrice, items[i].qty,
               items[i].taxRate, items[i].taxAmount, items[i].grossTotal);

    printf("\n---------------- TAX SUMMARY ----------------\n");
    printf("%-8s %15s %15s\n", "Slab", "Taxable Value", "Tax Collected");
    for (int i = 0; i < SLABS; i++)
        printf("%5.0f%%   %15.2f %15.2f\n", slabs[i], taxable[i], tax[i]);

    printf("\nSubtotal    : %.2f\n", subTotal);
    printf("Total tax   : %.2f\n", totalTax);
    printf("Grand total : %.2f\n", grandTotal);
    return 0;
}