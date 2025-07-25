#ifndef DISTANCE_H
#define DISTANCE_H
#include <curl/curl.h>

double degreesToRadians(double degrees);
double calculateDistance(double lat1, double lon1, double lat2, double lon2);
int getCoordinates(const char *address, double *latitude, double *longitude, CURL *curl_handle, const char *api_key);
double dis(const char* add1, const char* add2);
void calculateDistanceAndDeliveryTime(const char *user_address, const char *restaurant_address);

#endif // DISTANCE_H
