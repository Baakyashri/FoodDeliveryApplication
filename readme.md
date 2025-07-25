
# Food Delivery Application
 The source contains various modules and header files. The modules and header files used are listed below:
 a) login.c
 b) admin.c
 c) search.c
 d) cart.c
 e) recommend.c
 f) bill.c
 g) location.c
 h) final.c
 i) structures.h
 j) functions.h

 ### login.c
 This contains function definition of features for creation of account, forgot password and username and password checking

 ### admin.c
 This can be accessed upon entering "admin" and "1234" as username and password respectively. This contains function definitions of functions for addition and removal of food item and restaurant from the admin side. This is imported in login.

### search.c
This contains function definition for searching based on locality, restaurant name as well as food item

### cart.c
This contains function definition for adding, removing and displying items in cart

### recommend.c 
This contains function definition that help recommend food items for users based on their past orders

### bill.c
Contains function definitions for calculating and displaying bill

### location.c
contains function definitions for computing the distance between two addresses and calculating travel time between them. It established a connection to Bing MAPS and retrives latitude and longitude of a location using which the distance is calculated

### final.c
All the files are called and integrated here

### structures.h
This contains the all the structure definitions. It is imported in all the c files

### functions.h
This header file contains all the function prototype declerations

### Essential databases used
restaurants.csv
user_table.csv
(menus of various restaurants)
(file containing past orders of various users)

### Command to compile the integrated files
gcc final.c login.c  search.c cart.c bill.c distance.c cJSON.c -o final -I"C:\curl\curl-8.8.0_1-win32-mingw\include" -L"C:\curl\curl-8.8.0_1-win32-mingw\lib" -lcurl