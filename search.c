#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "structures.h"
#include "functions.h"
#include "distance.h"
void trim(char* str) {
    char* end;

    while (isspace((unsigned char)*str)) str++;

    if (*str == 0) 
        return;

    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    
    *(end + 1) = 0;
}
int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}


int category_check(struct restaurant_details* restaurant, char* search_category, int restaurant_count) {
    char input[30];
    int keep_searching = 1; 

    while (keep_searching) {
        if (strcmp(search_category, "restaurant") == 0) {
            printf("Enter restaurant name: ");
            scanf(" %[^\n]", input);
            for (int i = 0; i < restaurant_count; i++) {
                if (strcmp(strlwr(restaurant[i].restaurant_name), strlwr(input)) == 0) {
                    return i;
                }
            }
            printf("Restaurant not found.\n");
        }
        else if (strcmp(search_category, "locality") == 0) {
            char user_address[100];
            printf("Enter your address: ");
            scanf(" %[^\n]", user_address);

            typedef struct {
                int index;
                double distance;
            } RestaurantDistance;

            RestaurantDistance distances[restaurant_count];

            printf("Enter locality name: ");
            scanf(" %[^\n]", input);
            printf("Restaurants in %s:\n", input);
            int found = 0;
            int j = 0;

            for (int i = 0; i < restaurant_count; i++) {
                if (strcmp(strlwr(restaurant[i].restaurant_locality), strlwr(input)) == 0) {
                    distances[j].index = i;
                    distances[j].distance = dis(user_address, restaurant[i].restaurant_address);
                    j++;
                    found = 1;
                }
            }

            if (!found) {
                printf("Locality not present.\n");
                continue;
            }

            qsort(distances, j, sizeof(RestaurantDistance), compare);

            for (int i = 0; i < j; i++) {
                int idx = distances[i].index;
                printf("%s  - Distance: %.2f meters\n", restaurant[idx].restaurant_name, distances[i].distance);
            }

            strcpy(search_category, "restaurant");
        }
        else if (strcmp(search_category, "menu") == 0) {
            printf("Enter food item to search for: ");
            scanf(" %[^\n]", input);
            printf("Restaurants having %s in their menu:\n", input);
            char** restaurant_with_food = malloc(sizeof(char*) * restaurant_count);
            if (restaurant_with_food == NULL) {
                perror("Memory allocation failed");
                return EXIT_FAILURE;
            }

            int a = 0;
            for (int i = 0; i < restaurant_count; i++) {
                FILE* menu = fopen(restaurant[i].menu, "r");
                if (menu == NULL) {
                    perror("Unable to open menu file");
                    continue;
                }

                char food[30], type[25], cost[5], ratings[10];
                while (fscanf(menu, " %29[^,],%24[^,],%4[^,],%9[^\n]\n", food, type, cost, ratings) != EOF) {
                    trim(food); 
                    if (strcmp(strlwr(input), strlwr(food)) == 0) {
                        restaurant_with_food[a] = malloc(strlen(restaurant[i].restaurant_name) + 1);
                        if (restaurant_with_food[a] == NULL) {
                            perror("Memory allocation failed");
                            fclose(menu);
                            return EXIT_FAILURE;
                        }
                        strcpy(restaurant_with_food[a], restaurant[i].restaurant_name);
                        a++;
                    }
                }
                fclose(menu);
            }

            if (a == 0) {
                printf("No restaurants found with %s in their menu.\n", input);
            }
            else
            {
               
                for (int i = 0; i < a; i++) {
                    printf("%s\n", restaurant_with_food[i]);
                    free(restaurant_with_food[i]); 
                }
                search_category = "restaurant";
                continue;
            }

            free(restaurant_with_food); 
        }
        else
        {
            break;
        }
        printf("Do you want to continue searching? (1/0): ");
        scanf("%d", &keep_searching);
        if (keep_searching == 0)
        {
            break;
        }
        while (getchar() != '\n');
    }

    return -1; // Not found
}

void print_space(int num)
{
    for (int i = 0; i <= num; i++)
    {
        printf(" ");
    }
}

int search() 
{
    
    int restaurant_count;
    int cont = 1;
    struct restaurant_details* restaurant = read_restaurant(&restaurant_count);
    while (1) 
    {
        printf("Enter search category (restaurant/locality/menu): ");
        char search_category[30];
        scanf("%s", search_category);
        if (strcmp(strlwr(search_category),"no")==0)
        {
            break;
        }
        int index = category_check(restaurant, strlwr(search_category), restaurant_count);
        if (index != -1) 
        {
            trim(restaurant[index].menu);
            FILE* search = fopen(restaurant[index].menu, "r");
            if (search == NULL) {
                perror("Failed to open menu file");
                continue;
            }
            char food[50],type[25],cost[5],ratings[10];
            printf("\n\n\t\t\t\t\t\tMENU\n\n\n");
            while (fscanf(search, "%49[^,],%24[^,],%4[^,],%9s", food, type, cost, ratings)!= EOF)//ONE EXTRA ROW IS COMING
            {
                if (strcmp(food, "\n") == 0)
                {
                    break;
                }
              
                printf("%-49s", food);
                print_space(4);
                printf("%-24s", type);
                print_space(4);
                printf("%-4s", cost);
                print_space(4);
                printf("%-4s", ratings);
                printf("\n");

            }

            fclose(search);
            printf("\nDo you want to continue searching?(1/0):");
            scanf("%d", &cont);
            if (cont==0)
            {
                break;
            }
   
        }
        else
        {
            printf("Invalid search category or no match found, retry\n");
            continue;
        }
    }
    free(restaurant);
    return 0;
}
