#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "structures.h"
#include "functions.h"
#include "recommend2.c"

#define MAX_ITEMS 100
#define BUFFER_SIZE 256


char *remove_spaces(char *str) 
{
    int len = strlen(str);
    int count = 0;
    for (int i = 0; i < len; i++) {
        if (str[i] != ' ') {
            str[count++] = str[i];
        }
    }
    str[count] = '\0'; 
    return str; // Null-terminate the new string
}

struct restaurant_details *read_restaurant(int *restaurant_count) 
{
  struct restaurant_details *restaurant = (struct restaurant_details *)malloc(100 * sizeof(struct restaurant_details));
  if (restaurant == NULL) {
    perror("Failed to allocate memory");
    exit(EXIT_FAILURE);
  }

  FILE *fp1 = fopen("C:\\Users\\Chithra\\Desktop\\C main project\\restaurants.csv","r");
  if (fp1 == NULL) {
    perror("Failed to open file");
    free(restaurant);
    exit(EXIT_FAILURE);
  }

  char line[1024];
  if (fgets(line, sizeof(line), fp1) == NULL) {
    perror("Error reading header line");
    free(restaurant);
    fclose(fp1);
    exit(EXIT_FAILURE);
  }

  int i = 0;
  while (fgets(line, sizeof(line), fp1) != NULL) {
    line[strcspn(line, "\n")] = 0;
    sscanf(line, "%29[^,],%29[^,],%99[^,],%74[^\n]",
           restaurant[i].restaurant_name, restaurant[i].restaurant_locality,
           restaurant[i].restaurant_address, restaurant[i].menu);
    i++;
  }
  *restaurant_count = i;
  fclose(fp1);
  return restaurant;
}


struct MenuItem *read_menu_items(const char *filename, struct MenuItem *menu, int *item_count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[256];
    *item_count = 0;

    while (fgets(line, sizeof(line), file)) {
        if (line[0] == '\n' || line[0] == '\0') {
            continue;  // Skip empty lines
        }

        // Tokenize the line
        char *type = strtok(line, ",");
        char *item = strtok(NULL, ",");
        char *cost_str = strtok(NULL, ",");

        if (type != NULL && item != NULL && cost_str != NULL) {
            // Remove leading and trailing whitespaces
            while (isspace((unsigned char)*type)) {
                type++;
            }
            char *newline = strchr(item, '\n');
            if (newline != NULL) {
                *newline = '\0';
            }

            while (isspace((unsigned char)*item)) {
                item++;
            }
            while (isspace((unsigned char)*cost_str)) {
                cost_str++;
            }

            // Convert cost to float
            float cost = atof(cost_str);

            // Store the data in the structure
            strcpy(menu[*item_count].type, type);
            strcpy(menu[*item_count].item, item);
            menu[*item_count].cost = cost;

            (*item_count)++;
        }
    }
    fclose(file);
    return menu;
}

int add_to_cart(struct cart *carts, char res_name[50], char item[50], int *cart_size, int add_quantity,char past_orders[75])
{
    int restaurant_count;
    struct restaurant_details *restaurant = read_restaurant(&restaurant_count);
    struct MenuItem *MENU_ITEM = (struct MenuItem*)malloc(100 * sizeof(struct MenuItem) );   
    int flag=0; 
    int flag1=0;
    int item_count;
    if (*cart_size==0)
    {
        for(int i=0;i<restaurant_count;i++)
        {
            
            if(strcmp(strlwr(res_name), strlwr(restaurant[i].restaurant_name))==0)
            {
                
                struct MenuItem *menu = read_menu_items(restaurant[i].menu, MENU_ITEM, &item_count);//item_count number of items in that particular restaurant
                flag=1;
                for (int j = 0; j < item_count; j++) 
                {
                    if (strcmp(strlwr(item),strlwr(menu[j].type)) == 0)
                    {
                        strncpy(carts[*cart_size].food_name,item,strlen(item));
                        strncpy(carts[*cart_size].restaurant_name,res_name,strlen(res_name));
                        carts[*cart_size].quantity = add_quantity;
                        carts[*cart_size].price = menu[j].cost*add_quantity;
                        (*cart_size)++;
                        printf(" %d %s successfully added to cart!!\n",add_quantity,item);
                        char past_ordersfile[50];
                        sprintf(past_ordersfile, "C:\\Users\\Chithra\\Desktop\\C main project\\%s", past_orders);
                        FILE *fp;
                        fp=fopen(past_ordersfile,"a");
                        fprintf(fp,"%20s,%30s,%d\n",item,res_name,add_quantity);
                        fclose(fp);
                        flag1=1;
                        printf("Recommendations based on your order:\n");

                        recommend(past_ordersfile, restaurant[i].menu,item);
                        
                        return 0;
                    }
                }
            }
        }
    }
    else
    {
        if(strcmp(strlwr(carts[0].restaurant_name),strlwr(res_name))!=0)
        {
            printf("Cannot order from two different restaurants!\n");
            flag=1;
            flag1=1;
            return 0;
        }
        else
        {
            for(int i=0;i<restaurant_count;i++)
            {
                if(strcmp(strlwr(res_name), strlwr(restaurant[i].restaurant_name))==0)
                {
                    struct MenuItem *menu = read_menu_items(restaurant[i].menu, MENU_ITEM, &item_count);
                    flag=1;
                    for (int j = 0; j < item_count; j++)
                    {
            
                        if (strcmp(strlwr(item),strlwr(menu[j].type)) == 0)
                        {
                                strncpy(carts[*cart_size].food_name,item,strlen(item));
                                strncpy(carts[*cart_size].restaurant_name,res_name,strlen(res_name));
                                carts[*cart_size].quantity = add_quantity;
                                carts[*cart_size].price = menu[j].cost*add_quantity;
                                (*cart_size)++;
                                printf(" %d %s successfully added to cart!!\n",add_quantity,item);
                                char past_ordersfile[50];
                                sprintf(past_ordersfile, "C:\\Users\\Chithra\\Desktop\\C main project\\%s", past_orders);
                                FILE *fp;
                                fp=fopen(past_ordersfile,"a");
                                fprintf(fp,"%20s,%30s,%d\n",item,res_name,add_quantity);
                                fclose(fp);
                                flag1=1;
                                printf("Recommendations based on your order:\n");
                                recommend(past_ordersfile, restaurant[i].menu,item);
                                return 0;
                        }
                    }
                }
            }
        }
    }
    if(flag==0)
    {
        printf("Restaurant not available!\n");
    }
    if (flag1==0) 
    {
        printf("Food item not available!\n");
    }
    return 0;   
}

int remove_cart(struct cart *carts, char res_name[50], char item[50], int *cart_size, int remove_quantity)
{
    int restaurant_count;
    //struct restaurant_details *restaurant = read_restaurant(&restaurant_count);
    for(int i=0;i<*cart_size;i++)
    {
        if(strcmp(strlwr(res_name), strlwr(carts[i].restaurant_name))==0 && strcmp(strlwr(item),strlwr(carts[i].food_name))==0)
        {

                if (remove_quantity >= carts[i].quantity) 
                    {
                        *cart_size -= carts[i].quantity;
                        carts[i].quantity = 0;
                        for(int g=i;g<*cart_size;g++)
                        {
                            carts[g+1] = carts[g];
                        }
                        (*cart_size)--;
                    } 
                    else 
                    {
                        carts[i].price=carts[i].price*(carts[i].quantity-remove_quantity)/carts[i].quantity;
                        carts[i].quantity -= remove_quantity;
                    }
                    
                    printf(" %d %s successfully removed from cart!!\n\n",remove_quantity,item);
                    return 1;
                
            
            
            return 0;
        }
        else
        {
            printf("Item not found in cart.\n");
        }

    }
}

void print_temp_cart(struct cart *carts, int *cart_size) 
{
    printf("\n\n\t\t\t\tCART\n\n");
    printf("Item\t\t\t\tQuantity\t\tRestaurant\t\tPrice\n");
    printf("------------------------------------------------------------------------------------------------------------------\n");
    for (int i = 0; i < *cart_size; i++) 
    {
        printf("%-20s\t\t%d\t\t%-20s\t\t%.2f\n\n\n", carts[i].food_name, carts[i].quantity, carts[i].restaurant_name, carts[i].price);
    }
}


int cart(char past_orders[75])
{
    
    int choice;
    char a1[BUFFER_SIZE];
    struct cart carts[MAX_ITEMS];
    int cart_size = 0 ; //number of unique items in cart...not total quantity of all items in cart
    char res_name[50];
    char item[50];
    printf("1. Add to cart\n2. Remove from cart\n3. Display temporary cart\n4. Quit\n");

    while (1) 
    {
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            int add_quantity;
            int remove_quantity;
            case 1:
                printf("Enter the confirmed restaurant name:");
                scanf("%[^\n]",res_name);
                getchar(); 
                printf("Enter the item to add from cart: ");
                scanf("%[^\n]",item);
                getchar(); 
                printf("Enter the quantity to add: ");
                scanf("%d", &add_quantity);
                getchar();
                add_to_cart(carts, res_name, item, &cart_size, add_quantity,past_orders);
                break;
            case 2:
                if (cart_size == 0) 
                {
                    printf("Cart is empty. Nothing to remove.\n");
                    break;
                }
                printf("Enter the confirmed restaurant name:");
                scanf("%[^\n]",res_name);
                getchar(); 
                printf("Enter the item to remove from cart: ");
                scanf("%[^\n]",item);
                getchar(); 
                printf("Enter the quantity to remove: ");
                scanf("%d", &remove_quantity);
                getchar();
                remove_cart(carts, res_name, item, &cart_size, remove_quantity);
                break;
            case 3:
                print_temp_cart(carts, &cart_size);
                break;
            case 4:
                if (cart_size == 0) 
                {
                    printf("\t\tCart is empty (>_<)\n\t\tSee you next time!!\n");
                    return 0;
                }
                printf("\t\t    Thanks for shopping with us!!!\n\t\t\t\t (*_*)\n\t\t\t\t/(   )\\ \n\n Your bill will be generated soon.");
                printf("\nEnter delivery address: ");
                fgets(a1, BUFFER_SIZE, stdin);
                a1[strcspn(a1, "\n")] = 0;
                bill(carts,a1);
                return 0;
            default:
                printf("\t\tInvalid choice. Please try again.\n");
        }
    }
    return 0;
}

