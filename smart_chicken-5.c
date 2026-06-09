#include <stdio.h>
#include <string.h>
#include <time.h>

#define PRICE_WHOLE_CHICKEN 15000.00
#define PRICE_LIVER 8000.00
#define PRICE_GIZZARDS 15000.00
#define PRICE_WINGS 12000.00
#define PRICE_BREASTS 10000.00
#define DELIVERY_FEE 5000.00

int main() {
    int choice;
    float weight_kg;
    float current_cost = 0.0;
    float grand_total = 0.0; 
    float price_per_kg = 0.0;
    char *item_name = "";
    char delivery_choice;
    char location[100];
    char employee_name[50];
    time_t now;
    struct tm *time_info;
    char time_str[30];

    // Arrays to store purchased items for receipt
    char *purchased_names[50];
    float purchased_weights[50];
    float purchased_costs[50];
    int item_count = 0;

    printf("---  Welcome to the Lunda Smart Chicken Sales  ---\n");

    // Get employee name at the start of the transaction
    printf("Enter Employee Name: ");
    fgets(employee_name, sizeof(employee_name), stdin);
    employee_name[strcspn(employee_name, "\n")] = '\0';

    // Record transaction start time
    time(&now);
    time_info = localtime(&now);
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", time_info);

    // Start a loop that continues until the user chooses option 0
    do {
        printf("\n------------------------------------------------------\n");
        printf("Current Grand Total: %.2f\n", grand_total);
        printf("Please select the item you wish to purchase:\n");
        printf("1. Whole Chicken (%.2f / kg)\n", PRICE_WHOLE_CHICKEN);
        printf("2. Chicken Liver (%.2f / kg)\n", PRICE_LIVER);
        printf("3. Chicken Gizzards (%.2f / kg)\n", PRICE_GIZZARDS);
        printf("4. Chicken Wings (%.2f / kg)\n", PRICE_WINGS);
        printf("5. Chicken Breasts (%.2f / kg)\n", PRICE_BREASTS);
        printf("0. FINISH TRANSACTION and Get Total Bill\n");
        printf("------------------------------------------------------\n");
        printf("Enter your choice (0-5): ");

        if (scanf("%d", &choice) != 1) {
            printf("\n Invalid input. Please enter a number.\n");

            while (getchar() != '\n');
            continue; 
        }

        if (choice == 0) {
            break; 
        }

        // Determine the price and item name based on the choice
        switch (choice) {
            case 1:
                price_per_kg = PRICE_WHOLE_CHICKEN;
                item_name = "Whole Chicken";
                break;
            case 2:
                price_per_kg = PRICE_LIVER;
                item_name = "Chicken Liver";
                break;
            case 3:
                price_per_kg = PRICE_GIZZARDS;
                item_name = "Chicken Gizzards";
                break;
            case 4:
                price_per_kg = PRICE_WINGS;
                item_name = "Chicken Wings";
                break;
            case 5:
                price_per_kg = PRICE_BREASTS;
                item_name = "Chicken Breasts";
                break;
            default:
                printf("\n Error: Invalid choice selected. Please select a number from 0 to 5.\n");
                continue; 
        }

        printf("\nYou have selected: **%s**\n", item_name);
        printf("Enter the weight in kilograms (e.g., 1.5, 0.75): ");

        if (scanf("%f", &weight_kg) != 1 || weight_kg <= 0) {
            printf(" Invalid weight input. Please enter a positive numerical weight.\n");
 
            while (getchar() != '\n');
            continue; 
        }

        current_cost = weight_kg * price_per_kg;
        grand_total += current_cost;

        // Store item details for receipt
        purchased_names[item_count] = item_name;
        purchased_weights[item_count] = weight_kg;
        purchased_costs[item_count] = current_cost;
        item_count++;

        printf("Added %.2f kg of %s to the bill. Cost: %.2f\n", weight_kg, item_name, current_cost);

    } while (choice != 0);

    printf("\n\n--- FINAL TRANSACTION SUMMARY ---\n");
    printf("Employee         : %s\n", employee_name);
    printf("Transaction Time : %s\n", time_str);
    printf("----------------------------------------\n");
    if (grand_total > 0) {

        // --- ITEMIZED LIST ---
        printf("%-20s %8s %12s\n", "Item", "Weight(kg)", "Cost");
        printf("----------------------------------------\n");
        for (int i = 0; i < item_count; i++) {
            printf("%-20s %8.2f %12.2f\n", purchased_names[i], purchased_weights[i], purchased_costs[i]);
        }
        printf("----------------------------------------\n");
        printf("Subtotal                       : %.2f\n", grand_total);

        // --- DELIVERY SECTION ---
        printf("\n--- DELIVERY OPTIONS ---\n");
        printf("Would you like a delivery? (Yes/No): ");
        while (getchar() != '\n'); // clear input buffer
        scanf("%c", &delivery_choice);

        if (delivery_choice == 'Y' || delivery_choice == 'y') {
            // Ask for delivery location
            printf("\nPlease enter your delivery location: ");
            while (getchar() != '\n'); // clear input buffer
            fgets(location, sizeof(location), stdin);
            // Remove trailing newline from fgets
            location[strcspn(location, "\n")] = '\0';

            grand_total += DELIVERY_FEE;

            printf("\n----------------------------------------\n");
            printf("Subtotal                       : %.2f\n", grand_total - DELIVERY_FEE);
            printf("Delivery Fee                   : %.2f\n", DELIVERY_FEE);
            printf("Delivery Location              : %s\n", location);
            printf("----------------------------------------\n");
            printf("GRAND TOTAL DUE (with delivery): %.2f\n", grand_total);
            printf("\nYour order will be delivered to: %s\n", location);
        } else {
            printf("\nNo delivery selected. No delivery fee added.\n");
            printf("----------------------------------------\n");
            printf("GRAND TOTAL DUE                : %.2f\n", grand_total);
            printf("\nPlease come to the counter to collect your order.\n");
        }

        printf("\nThank you for your business!\n");
    } else {
        printf("No items were purchased. Transaction cancelled.\n");
    }

    printf("----------------------------------------\n");

    return 0;
}
