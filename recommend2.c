#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define NUM_FOODS 1000
#define NUM_FEATURES 3

typedef struct {
    char* food;
    char* type;
    float cost;
    float ratings;
} FoodItem;

typedef struct {
    char* food;
    char* restaurant;
    int quantity;
} UserOrder;

double encode_food_type(const char* type) {
    // Implement a better encoding method, e.g., one-hot encoding or embeddings
    double hash = 0;
    while (*type) {
        hash = hash * 31 + *type++;
    }
    return fmod(hash, 1000); // Example hash function
}

void normalize_features(double vectors[NUM_FOODS][NUM_FEATURES], int size) {
    double mean[NUM_FEATURES] = {0};
    double stddev[NUM_FEATURES] = {0};

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < NUM_FEATURES; j++) {
            mean[j] += vectors[i][j];
        }
    }

    for (int j = 0; j < NUM_FEATURES; j++) {
        mean[j] /= size;
    }

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < NUM_FEATURES; j++) {
            stddev[j] += (vectors[i][j] - mean[j]) * (vectors[i][j] - mean[j]);
        }
    }

    for (int j = 0; j < NUM_FEATURES; j++) {
        stddev[j] = sqrt(stddev[j] / size);
    }

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < NUM_FEATURES; j++) {
            vectors[i][j] = (vectors[i][j] - mean[j]) / stddev[j];
        }
    }
}

FoodItem* read_food_menu(const char* filename, int* size) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return NULL;
    }

    FoodItem* food_menu = (FoodItem*)malloc(NUM_FOODS * sizeof(FoodItem));
    if (food_menu == NULL) {
        perror("Memory allocation failed");
        fclose(file);
        return NULL;
    }

    int i = 0;
    char buffer[1024];

    while (fgets(buffer, sizeof(buffer), file) && i < NUM_FOODS) {
        char* food = strtok(buffer, ",");
        char* type = strtok(NULL, ",");
        char* cost_str = strtok(NULL, ",");
        char* ratings_str = strtok(NULL, ",");

        if (!food || !type || !cost_str || !ratings_str) {
            continue;
        }

        food_menu[i].food = strdup(food);
        food_menu[i].type = strdup(type);
        food_menu[i].cost = atof(cost_str);
        food_menu[i].ratings = atof(ratings_str);
        i++;
    }

    fclose(file);
    *size = i;
    return food_menu;
}

UserOrder* read_user_orders(const char* filename, int* size) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return NULL;
    }

    UserOrder* user_orders = (UserOrder*)malloc(NUM_FOODS * sizeof(UserOrder));
    if (user_orders == NULL) {
        perror("Memory allocation failed");
        fclose(file);
        return NULL;
    }

    int i = 0;
    char buffer[1024];

    while (fgets(buffer, sizeof(buffer), file) && i < NUM_FOODS) {
        char* food = strtok(buffer, ",");
        char* restaurant = strtok(NULL, ",");
        char* quantity_str = strtok(NULL, ",");

        if (!food || !restaurant || !quantity_str) {
            continue; // Skip malformed lines
        }

        user_orders[i].food = strdup(food);
        user_orders[i].restaurant = strdup(restaurant);
        user_orders[i].quantity = atoi(quantity_str);
        i++;
    }

    fclose(file);
    *size = i;
    return user_orders;
}

void vectorize_food_data(FoodItem* food_menu, double vectors[NUM_FOODS][NUM_FEATURES], int size) {
    for (int i = 0; i < size; i++) {
        vectors[i][0] = encode_food_type(food_menu[i].type);
        vectors[i][1] = food_menu[i].cost;
        vectors[i][2] = food_menu[i].ratings;
    }
    normalize_features(vectors, size);
}

double cosine_similarity(double vectors[NUM_FOODS][NUM_FEATURES], int food_index, int target_index) {
    double dot_product = 0.0;
    double magnitude_v1 = 0.0;
    double magnitude_v2 = 0.0;

    for (int i = 0; i < NUM_FEATURES; i++) {
        dot_product += vectors[food_index][i] * vectors[target_index][i];
        magnitude_v1 += vectors[food_index][i] * vectors[food_index][i];
        magnitude_v2 += vectors[target_index][i] * vectors[target_index][i];
    }

    magnitude_v1 = sqrt(magnitude_v1);
    magnitude_v2 = sqrt(magnitude_v2);

    return dot_product / (magnitude_v1 * magnitude_v2);
}

void recommend_food(const char* food, double vectors[NUM_FOODS][NUM_FEATURES], FoodItem* food_menu, int size) {
    int food_index = -1;
    for (int i = 0; i < size; i++) {
        if (strcmp(strlwr(food_menu[i].food), food) == 0) 
        {
            food_index = i;
            break;
        }
    }
    if (food_index == -1) {
        printf("Food not found\n");
        return;
    }

    double distances[NUM_FOODS];
    for (int i = 0; i < size; i++) {
        if (i != food_index) {
            distances[i] = cosine_similarity(vectors, food_index, i);
        } else {
            distances[i] = -1.0; // Ignore self-comparison
        }
    }

    // Sort foods based on distances
    int sorted_indices[NUM_FOODS];
    for (int i = 0; i < size; i++) {
        sorted_indices[i] = i;
    }

    for (int i = 0; i < size; i++) {
        for (int j = i + 1; j < size; j++) {
            if (distances[sorted_indices[i]] < distances[sorted_indices[j]]) {
                int temp = sorted_indices[i];
                sorted_indices[i] = sorted_indices[j];
                sorted_indices[j] = temp;
            }
        }
    }

    // Print top 5 recommended foods
    printf("Top 5 recommended foods for %s:\n", food);
    for (int i = 1; i < 6 && i < size; i++) {
        int idx = sorted_indices[i];
        printf("%s\n", food_menu[idx].food);
    }
}

int recommend(const char* user_past_order_file, const char* restaurant_menu_file, const char* order) {
    
    int menu_size, orders_size;
    FoodItem* food_menu = read_food_menu(restaurant_menu_file, &menu_size);
    UserOrder* user_orders = read_user_orders(user_past_order_file, &orders_size);

    if (food_menu == NULL || user_orders == NULL) {
        printf("Error reading menu or user orders.\n");
        return 1;
    }

    double vectors[NUM_FOODS][NUM_FEATURES];
    vectorize_food_data(food_menu, vectors, menu_size);

    // Recommend based on a sample food item from user orders
    if (orders_size > 0) {        
        recommend_food(order, vectors, food_menu, menu_size);
    } else 
    {
        printf("No user orders found.\n");
    }

    // Free allocated memory
    for (int i = 0; i < menu_size; i++) {
        free(food_menu[i].food);
        free(food_menu[i].type);
    }
    free(food_menu);

    for (int i = 0; i < orders_size; i++) {
        free(user_orders[i].food);
        free(user_orders[i].restaurant);
    }
    free(user_orders);

    return 0;
}

