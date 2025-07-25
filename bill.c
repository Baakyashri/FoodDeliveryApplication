#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "structures.h"
#include "functions.h"
#include "distance.h"
#include "restaurant.h"

#define MAX_ITEMS 100
#define BUFFER_SIZE 256

// Function to validate credit card number using Luhn algorithm
int validate_CreditCard_no(const char *ccNumber) 
{
    int len = strlen(ccNumber);
    int sum = 0;
    int alternate = 0;

    // Check for basic format and length
    if (len != 16) {
        return 0;
    }

    // Reverse iterate over digits
    for (int i = len - 1; i >= 0; i--) {
        int digit = ccNumber[i] - '0';

        if (alternate) {
            digit *= 2;
            if (digit > 9) {
                digit -= 9;
            }
        }

        sum += digit;
        alternate = !alternate;
    }

    // Valid if sum is multiple of 10
    return (sum % 10 == 0);
}

// Function to validate CVV
int validate_CVV(const char *cvv) 
{
    int len = strlen(cvv);

    // CVV should be 3 or 4 digits long
    if (len != 3 && len != 4) {
        return 0;
    }

    // Check if all characters are digits
    for (int i = 0; i < len; i++) {
        if (!isdigit(cvv[i])) {
            return 0;
        }
    }

    return 1;
}

int cod_pay()
{
    printf("Food is on the way!! >_<");
    printf("Your receipt will be generated once the payment is done.");
    printf("Thank you!");
    return 0;
}

int online_pay(float grand_total)
{
    int amount;
    char ccNumber[20];
    char cvv[5]; 

    printf("Enter credit card number: ");
    scanf("%s", ccNumber);
    getchar();

    printf("Enter CVV: ");
    scanf("%s", cvv);
    getchar();

    printf("Enter the amount: ");
    scanf("%d", &amount);
    getchar();

    // Validate payment credentials
    if (validate_CreditCard_no(ccNumber) && validate_CVV(cvv)) 
    {
        if (amount < grand_total)
        {
            printf("Please provide the full amount.\n");
        }
        if (amount == grand_total)
        {
            printf("\t\tPayment done!! >_<\n");
            printf("Receipt will be generated soon.\n");
        }
    }
    else 
    {
        printf("Invalid payment credentials.\n");
        printf("Kindly provide the valid payment credentials:)\n");
        online_pay(grand_total);
    }
}

int bill(struct cart carts[], const char *user_address)
{
    int count = 0;
    // Calculate total sum of prices
    float sum = 0.0;
    for (int i = 0; i < MAX_ITEMS && carts[i].food_name[0] != '\0'; i++) {
        sum += carts[i].price;
        count++;
    }
    float discount = sum * 0.1;
    float gst = sum * 0.20;
    printf("\n");
    printf("_________________________________________________________________________________________________________\n");
    printf("===============================                     BILL                      ===========================\n");
    printf("_________________________________________________________________________________________________________\n");
    printf("*********************************************************************************************************\n");
    printf("\n");
    // Get current time
    time_t current_time;
    time(&current_time);

    // Convert to local time
    struct tm *local_time = localtime(&current_time);

    // Print the date
    printf("Today's Date: %d-%02d-%02d\n", local_time->tm_year + 1900, local_time->tm_mon + 1, local_time->tm_mday);
    printf("\n");
    printf("__________________________________________________________________________________________________________\n");
    printf("S.no\tRESTAURANT\t\t\tITEM\t\t\t\tQUANTITY\tPRICE\n");
    printf("----\t----------\t\t\t----\t\t\t\t--------\t-----\n");
    for (int i = 0; i < count; i++) 
    {
        printf("%-4d\t%-24s\t%-24s\t%-8d\t%f\n", i + 1, carts[i].restaurant_name, carts[i].food_name, carts[i].quantity, carts[i].price);
    }
    printf("_________________________________________________________________________________________________________\n");
    printf("\t\t\t\t\tTOTAL : %f\n", sum);
    printf("\t\t\t\t\tDISCOUNT : %f\n", discount);
    printf("\t\t\t\t\tGST : %f\n", gst);
    printf("\t\t\t\t\tGRAND TOTAL : %f ONLY/-\n", sum - discount + gst);
    printf("THANK YOU!!\n");
    printf("Your satisfaction is our priority.\n");
    printf("We're here for you, every step of the way!\n");
    printf("_________________________________________________________________________________________________________\n");
    
    char a2[BUFFER_SIZE];
    int restaurant_count;
    struct restaurant_details* restaurants = read_restaurant(&restaurant_count);
    int found = 0;
    for (int i = 0; i < restaurant_count; i++) {
        if (strcmp(strlwr(restaurants[i].restaurant_name), strlwr(carts[0].restaurant_name)) == 0) {
            strcpy(a2, restaurants[i].restaurant_address);
            found = 1;
            break;
        }
    }
    //printf("Restaurant address:%s",a2);
    calculateDistanceAndDeliveryTime(user_address,a2);
    
    printf("\n\n\n1. Online Payment\n2. Cash on Delivery\nEnter mode of payment: ");
    int pay;
    scanf("%d", &pay);
    if (pay == 1)
    {
        online_pay(sum - discount + gst);
    }
    else if (pay == 2)
    {
        cod_pay();
    }
    else
    {
        printf("Invalid choice\n");
    }
    return 0;
}
