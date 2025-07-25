#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structures.h"
#include "functions.h"
struct restaurant_details* read_restaurants(int* restaurant_count) 
{
    FILE* fp = fopen("restaurants.csv", "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    struct restaurant_details* restaurants = (struct restaurant_details*)malloc(100 * sizeof(struct restaurant_details));
    if (restaurants == NULL) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }

    char line[256];
    fgets(line, sizeof(line), fp);

    int i = 0;
    while (fgets(line, sizeof(line), fp) != NULL && i < 100) {
        line[strcspn(line, "\n")] = 0;
        sscanf(line, "%29[^,],%29[^,],%99[^,],%74[^\n]", restaurants[i].restaurant_name, restaurants[i].restaurant_locality, restaurants[i].restaurant_address, restaurants[i].menu);
        i++;
    }

    *restaurant_count = i;
    fclose(fp);
    return restaurants;
}


void write_restaurants(struct restaurant_details* restaurants, int restaurant_count) {
    FILE* fp = fopen("restaurants.csv", "w");
    if (fp == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    fprintf(fp, "restaurant_name,restaurant_locality,restaurant_address,menu\n");
    for (int i = 0; i < restaurant_count; i++) {
        fprintf(fp, "%s,%s,%s,%s\n", restaurants[i].restaurant_name, restaurants[i].restaurant_locality, restaurants[i].restaurant_address, restaurants[i].menu);
    }

    fclose(fp);
}

void add_restaurant(struct restaurant_details new_restaurant) {
    int restaurant_count;
    struct restaurant_details* restaurants = read_restaurants(&restaurant_count);
    restaurants[restaurant_count] = new_restaurant;
    write_restaurants(restaurants, restaurant_count + 1);
    free(restaurants);

    FILE* mf = fopen(new_restaurant.menu, "w");
    if (mf == NULL) {
        perror("Error creating menu file");
        exit(EXIT_FAILURE);
    }

    fprintf(mf, "food_item,type,cost,rating\n");

    int num_items;
    printf("Enter number of menu items: ");
    scanf("%d", &num_items);

    struct menu_details item;
    for (int i = 0; i < num_items; i++) {
        printf("Enter food item %d name: ", i + 1);
        scanf(" %[^\n]", item.food_item);
        printf("Enter food item %d type: ", i + 1);
        scanf(" %[^\n]", item.type);
        printf("Enter food item %d cost: ", i + 1);
        scanf(" %[^\n]", item.cost);
        printf("Enter food item %d rating: ", i + 1);
        scanf(" %[^\n]", item.rating);
        fprintf(mf, "%s,%s,%s,%s\n", item.food_item, item.type, item.cost, item.rating);
    }

    fclose(mf);

    printf("Restaurant and menu items added successfully.\n");
}

void display_restaurants() {
    int restaurant_count;
    struct restaurant_details* restaurants = read_restaurants(&restaurant_count);

    printf("List of restaurants:\n");
    printf("Name");
    print_space(25);
    printf("Locality");
    print_space(25);
    printf("Address");
    print_space(16);
    printf("\n");
    for (int i = 0; i < restaurant_count; i++) {
        printf("%-29s", restaurants[i].restaurant_name);
        print_space(4);
        printf("%-30s", restaurants[i].restaurant_locality);
        print_space(4);
        printf("%-199s", restaurants[i].restaurant_address);
        printf("\n");
    }

    free(restaurants);
}


void delete_restaurant(struct restaurant_details* restaurants, int* restaurant_count, char* name) {
    int found = 0;
    for (int i = 0; i < *restaurant_count; i++) {
        if (strcmp(restaurants[i].restaurant_name, name) == 0) {
            for (int j = i; j < *restaurant_count - 1; j++) {
                restaurants[j] = restaurants[j + 1];
            }
            (*restaurant_count)--;
            found = 1;
            break;
        }
    }

    if (found) {
        write_restaurants(restaurants, *restaurant_count);
        printf("Restaurant deleted successfully.\n");
    } else {
        printf("Restaurant not found :(\n");
    }
}

void add_menu(struct restaurant_details* restaurants, int restaurant_count, char* name) {
    int found = 0;
    for (int i = 0; i < restaurant_count; i++) {
        if (strcmp(restaurants[i].restaurant_name, name) == 0) {
            FILE* menu_file = fopen(restaurants[i].menu, "a");
            if (menu_file == NULL) {
                perror("Error opening menu file");
                return;
            }

            char food_item[30], food_type[20], food_cost[10], food_ratings[5];
            printf("Enter the name of the new food item: ");
            scanf(" %[^\n]", food_item);
            printf("Enter the type of the new food item: ");
            scanf(" %[^\n]", food_type);
            printf("Enter the cost of the new food item: ");
            scanf(" %[^\n]", food_cost);
            printf("Enter the ratings of the new food item: ");
            scanf(" %[^\n]", food_ratings);

            fprintf(menu_file, "%s,%s,%s,%s\n", food_item, food_type, food_cost, food_ratings);
            fclose(menu_file);
            found = 1;
            break;
        }
    }

    if (found) {
        printf("Menu item added successfully.\n");
    } else {
        printf("Restaurant not found.\n");
    }
}

void remove_menu(struct restaurant_details* restaurants, int restaurant_count, char* name) {
    int found = 0;
    for (int i = 0; i < restaurant_count; i++) {
        if (strcmp(restaurants[i].restaurant_name, name) == 0) {
            FILE* menu_file = fopen(restaurants[i].menu, "r");
            if (menu_file == NULL) {
                perror("Error opening menu file");
                return;
            }

            FILE* temp_file = fopen("temp.csv", "w");
            if (temp_file == NULL) {
                perror("Error opening temporary file");
                fclose(menu_file);
                return;
            }

            char food_item[30], food_type[20], food_cost[10], food_ratings[5];
            char food_to_remove[30];
            printf("Enter the name of the food item to delete: ");
            scanf(" %[^\n]", food_to_remove);

            int item_found = 0;
            while (fscanf(menu_file, "%29[^,],%19[^,],%9[^,],%4[^\n]\n", food_item, food_type, food_cost, food_ratings) != EOF) {
                if (strcmp(food_item, food_to_remove) != 0) {
                    fprintf(temp_file, "%s,%s,%s,%s\n", food_item, food_type, food_cost, food_ratings);
                } else {
                    item_found = 1;
                }
            }

            fclose(menu_file);
            fclose(temp_file);

            if (item_found) {
                remove(restaurants[i].menu);
                rename("temp.csv", restaurants[i].menu);
                printf("Menu item removed successfully.\n");
            } else {
                remove("temp.csv");
                printf("Food item not found in the menu.\n");
            }

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Restaurant not found.\n");
    }
}

int admin() {
    int choice;
    struct restaurant_details* restaurants;
    int restaurant_count;
    printf("\n\n\t\t\tWelcome Admin\n");


    do {
        printf("\t1. Add Restaurant\n");
        printf("\t2. Display Restaurants\n");
        printf("\t3. Delete Restaurant\n");
        printf("\t4. Add to Menu\n");
        printf("\t5. Remove from Menu\n");
        printf("\t6. Exit\n");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                {
                    struct restaurant_details new_restaurant;
                    printf("Enter restaurant name: ");
                    scanf(" %[^\n]", new_restaurant.restaurant_name);
                    printf("Enter restaurant locality: ");
                    scanf(" %[^\n]", new_restaurant.restaurant_locality);
                    printf("Enter restaurant address: ");
                    scanf(" %[^\n]", new_restaurant.restaurant_address);
                    printf("Enter menu file name: ");
                    scanf(" %[^\n]", new_restaurant.menu);
                    add_restaurant(new_restaurant);
                }
                break;
            case 2:
                restaurants = read_restaurants(&restaurant_count);
                display_restaurants(restaurants, restaurant_count);
                free(restaurants);
                break;
            case 3:
                {
                    char name[30];
                    printf("Enter the name of the restaurant to delete: ");
                    scanf(" %[^\n]", name);
                    restaurants = read_restaurants(&restaurant_count);
                    delete_restaurant(restaurants, &restaurant_count, name);
                    free(restaurants);
                }
                break;
            case 4:
                {
                    char name[30];
                    printf("Enter the name of the restaurant to modify menu: ");
                    scanf(" %[^\n]", name);
                    restaurants = read_restaurants(&restaurant_count);
                    add_menu(restaurants, restaurant_count, name);
                    free(restaurants);
                }
                break;
            case 5:
                {
                    char name[30];
                    printf("Enter the name of the restaurant to modify menu: ");
                    scanf(" %[^\n]", name);
                    restaurants = read_restaurants(&restaurant_count);
                    remove_menu(restaurants, restaurant_count, name);
                    free(restaurants);
                }
                break;
            case 6:
                break;
            default:
                printf("\t\tInvalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}

