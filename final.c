//integrated code
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include "functions.h"
/*
#include "cart.c"
#include "recommend.c"
*/

void clearScreen();
int main()
{
    int log;
    char *username;
    printf("\n\t\tWelcome to BAB food delivery application!");
    printf("\n\t\t\t\t>_<");
    log=login(username);
    int user_count;
    struct user_details* records = read_user(&user_count);
    if(log>=0)
    {
        clearScreen();
        printf("\tLogin successful :)\n\tWelcome, %s!!\n",records[log].name);
        search();
        cart(records[log].past_orders);
    }
    return 0;
}

void clearScreen() 
{
#ifdef _WIN32
    system("cls"); // For Windows
#endif
}
