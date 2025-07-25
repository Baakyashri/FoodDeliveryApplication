#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <curl/curl.h>
#include "cJSON.h"
#include "distance.h"

#define BUFFER_SIZE 256
#define EARTH_RADIUS 6371.0 // Earth radius in kilometers

struct MemoryStruct {
    char *memory;
    size_t size;
};

static size_t WriteMemoryCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    struct MemoryStruct *mem = (struct MemoryStruct *)userp;

    char *ptr = realloc(mem->memory, mem->size + realsize + 1);
    if(ptr == NULL) {
        printf("not enough memory (realloc returned NULL)\n");
        return 0;
    }

    mem->memory = ptr;
    memcpy(&(mem->memory[mem->size]), contents, realsize);
    mem->size += realsize;
    mem->memory[mem->size] = 0;

    return realsize;
}

double degreesToRadians(double degrees) {
    return degrees * M_PI / 180.0;
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    double dLat = degreesToRadians(lat2 - lat1);
    double dLon = degreesToRadians(lon2 - lon1);

    double a = sin(dLat/2) * sin(dLat/2) +
               cos(degreesToRadians(lat1)) * cos(degreesToRadians(lat2)) *
               sin(dLon/2) * sin(dLon/2);
    double c = 2 * atan2(sqrt(a), sqrt(1-a));

    return EARTH_RADIUS * c * 1000; // Convert distance to meters
}

int getCoordinates(const char *address, double *latitude, double *longitude, CURL *curl_handle, const char *api_key) {
    struct MemoryStruct chunk;
    chunk.memory = malloc(1);
    chunk.size = 0;

    // URL encode the address
    char *encoded_address = curl_easy_escape(curl_handle, address, 0);

    char url[BUFFER_SIZE * 2];
    snprintf(url, sizeof(url), "http://dev.virtualearth.net/REST/v1/Locations?query=%s&key=%s", encoded_address, api_key);
    curl_free(encoded_address);

    curl_easy_setopt(curl_handle, CURLOPT_URL, url);
    curl_easy_setopt(curl_handle, CURLOPT_WRITEFUNCTION, WriteMemoryCallback);
    curl_easy_setopt(curl_handle, CURLOPT_WRITEDATA, (void *)&chunk);

    CURLcode res = curl_easy_perform(curl_handle);
    if(res != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        free(chunk.memory);
        return 0;
    }

    cJSON *json = cJSON_Parse(chunk.memory);
    if (json == NULL) {
        fprintf(stderr, "Error parsing JSON\n");
        free(chunk.memory);
        return 0;
    }

    cJSON *resourceSets = cJSON_GetObjectItem(json, "resourceSets");
    if (cJSON_IsArray(resourceSets)) {
        cJSON *resourceSet = cJSON_GetArrayItem(resourceSets, 0);
        cJSON *resources = cJSON_GetObjectItem(resourceSet, "resources");
        if (cJSON_IsArray(resources)) {
            cJSON *resource = cJSON_GetArrayItem(resources, 0);
            cJSON *point = cJSON_GetObjectItem(resource, "point");
            cJSON *coordinates = cJSON_GetObjectItem(point, "coordinates");

            if (cJSON_IsArray(coordinates)) {
                *latitude = cJSON_GetArrayItem(coordinates, 0)->valuedouble;
                *longitude = cJSON_GetArrayItem(coordinates, 1)->valuedouble;
            }
        }
    }
    cJSON_Delete(json);
    free(chunk.memory);
    return 1;
}

double dis(const char* add1, const char* add2) {
    CURL *curl_handle;
    curl_global_init(CURL_GLOBAL_ALL);
    curl_handle = curl_easy_init();

    const char *api_key = "AmjGmh_gj3krlnmmzTb-x0tTJJ_7H4szwGUPBnbWXOgdslcgsQZqfT1YgTP13xRD";

    double lat1, lon1, lat2, lon2;

    if (getCoordinates(add1, &lat1, &lon1, curl_handle, api_key) && 
        getCoordinates(add2, &lat2, &lon2, curl_handle, api_key)) {
        
        double distance = calculateDistance(lat1, lon1, lat2, lon2);
        curl_easy_cleanup(curl_handle);
        curl_global_cleanup();
        return distance;
    } else {
        printf("Failed to get coordinates for one or both addresses.\n");
    }

    curl_easy_cleanup(curl_handle);
    curl_global_cleanup();

    return -1;
}

void calculateDistanceAndDeliveryTime(const char *user_address, const char *restaurant_address) {
    CURL *curl_handle;
    curl_global_init(CURL_GLOBAL_ALL);
    curl_handle = curl_easy_init();

    const char *api_key = "AmjGmh_gj3krlnmmzTb-x0tTJJ_7H4szwGUPBnbWXOgdslcgsQZqfT1YgTP13xRD";

    double user_lat, user_lon, res_lat, res_lon;
    double speed=8; // Speed in meters per second

    if (!getCoordinates(user_address, &user_lat, &user_lon, curl_handle, api_key)) {
        printf("Failed to get coordinates for user address.\n");
        curl_easy_cleanup(curl_handle);
        curl_global_cleanup();
        return;
    }

    if (!getCoordinates(restaurant_address, &res_lat, &res_lon, curl_handle, api_key)) {
        printf("Failed to get coordinates for restaurant address.\n");
        curl_easy_cleanup(curl_handle);
        curl_global_cleanup();
        return;
    }

    double distance = calculateDistance(user_lat, user_lon, res_lat, res_lon);
    double delivery_time = distance / speed; // Calculate delivery time in seconds

    printf("Delivery address:\n%s\n", user_address);
    printf("Restaurant address:\n%s\n", restaurant_address);
    printf("Distance: %.2f meters\n", distance);
    printf("Estimated delivery time: %.2f minutes\n", delivery_time / 60); // Convert to minutes

    curl_easy_cleanup(curl_handle);
    curl_global_cleanup();
}

