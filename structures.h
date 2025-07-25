#ifndef STRUCTURES_H
#define STRUCTURES_H

struct restaurant_details {
  char restaurant_name[30];
  char restaurant_address[100];
  char restaurant_locality[30];
  char menu[100];
};

struct cart {
    char food_name[50];
    char restaurant_name[50];
    float price;
    float rating;
    int quantity;
};

struct user_details {
    char username[30];
    char name[20];
    char password[20];
    char phone_num[11];
    char past_orders[50];
};

struct MenuItem 
{
    char type[50];
    char item[50];
    float cost;
    float rating;
};

struct menu_details {
    char food_item[30];
    char type[20];
    char cost[10];
    char rating[5];
};

#endif // STRUCTURES_H
