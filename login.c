#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "admin_main.c"
#include "structures.h"
#include "functions.h"
struct user_details* read_user(int* user_count)
{
    struct user_details* users = (struct user_details*)malloc(100 * sizeof(struct user_details));
    if (users == NULL) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }

    FILE* fp = fopen("C:\\Users\\Chithra\\Desktop\\C main project\\user_table.csv", "r");
    if (fp == NULL) {
        perror("Failed to open file");
        free(users);
        exit(EXIT_FAILURE);
    }

    char line[1024];
    if (fgets(line, sizeof(line), fp) == NULL) {
        perror("Error reading header line");
        free(users);
        fclose(fp);
        exit(EXIT_FAILURE);
    }

    int i = 0;
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        line[strcspn(line, "\n")] = '\0';
        sscanf(line, "%29[^,],%19[^,],%19[^,],%10[^,],%50[^\n]", users[i].username,
            users[i].name, users[i].password, users[i].phone_num,users[i].past_orders);
        users[i].past_orders[strcspn(users[i].past_orders, "\n")] = '\0';

        i++;
    }
    *user_count = i;
    fclose(fp);
    return users;
}

int username_check(char* username, struct user_details* records, int user_count)
{
    for (int i = 0; i < user_count; i++)
    {
        if (strcmp(records[i].username, username) == 0)
        {
            return i;
        }
    }
    return -1;
}

void write_csv(const char* filename, struct user_details users[], int user_count) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    fprintf(file, "username,name,password,phone_number\n");

    for (int i = 0; i < user_count; i++) {
        fprintf(file, "%s,%s,%s,%s\n", users[i].username, users[i].name,
            users[i].password, users[i].phone_num);
    }

    fclose(file);
}

char* create_customer_file(const char* username)
{
    char* filename = (char*)malloc(100 * sizeof(char));
    sprintf(filename, "%s.csv", username);

    FILE* file = fopen(filename, "w");
    if (file == NULL) 
    {
        printf("Error creating file for customer %s.\n", username);
        free(filename);
        return NULL;
    }

    fclose(file);
    return filename;
}
int create_account()
{
    char name[20], username[30], passwd[20], confirm_passwd[20], phone_num[11];
    FILE* user;
    user = fopen("C:\\Users\\Chithra\\Desktop\\C main project\\user_table.csv", "a");
    if (user == NULL)
    {
        printf("Unable to open file");
        return 1;
    }

    printf("Enter Name: ");
    scanf("%s", name);

    int user_count;
    struct user_details* records = read_user(&user_count);

    while (1)
    {
        printf("Enter username: ");
        scanf("%s", username);
        int available = username_check(username, records, user_count);
        if (available != -1)
        {
            printf("Username already exists :(\n");
        }
        else
        {
            break;
        }
    }

    while (1)
    {
        printf("Enter password: ");
        scanf("%s", passwd);
        printf("Confirm password: ");
        scanf("%s", confirm_passwd);
        if (strcmp(passwd, confirm_passwd) == 0)
        {
            break;
        }
        else
        {
            printf("Oopss...Passwords don't match, retry!!\n");
        }
    }

    while (1)
    {
        printf("Enter phone number: ");
        scanf("%s", phone_num);
        if (strlen(phone_num) == 10)
        {
            break;
        }
        else
        {
            printf("Phone number should be 10 digits\n");
        }
    }

    // Create a new file for the customer and get the file path
    char* file_path = create_customer_file(username);
    if (file_path == NULL) 
    {
        fclose(user);
        free(records);
        return 1;
    }
    // Write data
    fprintf(user, "%s,%s,%s,%s,%s\n", username, name, passwd, phone_num, file_path);
    printf("Account created successfully! >_<\n");
    fclose(user);
    free(file_path);
    free(records);
    return 0;
}

int password_check(char* password, struct user_details* records, int user_count)
{
    for (int i = 0; i < user_count; i++)
    {
        if (strcmp(records[i].password, password) == 0)
        {
            return 1;
        }
    }
    return 0;
}

int forgot_passwd()
{
    int user_count;
    struct user_details* records = read_user(&user_count);
    if (records == NULL)
    {
        return 1;
    }

    char username[30], new_passwd[20], confirm_passwd[20];

    while (1)
    {
        printf("Enter the username: ");
        scanf("%s", username);
        int available = username_check(username, records, user_count);

        if (available != -1)
        {
            printf("Enter new password: ");
            scanf("%s", new_passwd);
            printf("Confirm password: ");
            scanf("%s", confirm_passwd);

            if (strcmp(new_passwd, confirm_passwd) == 0)
            {
                strncpy(records[available].password, new_passwd, 20);
                write_csv("C:\\Users\\Chithra\\Desktop\\C main project\\user_table.csv", records, user_count);
                printf("Password updated successfully >_<\n");
                break;
            }
            else
            {
                printf("Passwords don't match, retry!\n");
            }
        }
        else
        {
            printf("Username does not exist\n");
            break;
        }
    }
    free(records);
    return 0;
}

int login(char *username)
{
    char password[20];
    char login_reply[10];
    char cont[4];
    while (1)
    {
        printf("\nLogin/Signup: ");
        scanf("%s", login_reply);
        if (strcmp(strlwr(login_reply), "login") == 0)
        {
            printf("Enter the username: ");
            scanf("%s", username);
            if(strcmp(strlwr(username),"admin")==0)
            {
                printf("Enter password:");
                scanf("%s",password);
                if(strcmp(password,"1234")==0)
                {
                    printf("\t\t  Admin login successful!");
                    admin();
                    return -1;
                    break;
                }
                else
                {
                    printf("\t\tPassword,incorrect!(*_*)\nDo you want to continue?(yes/no):");
                    scanf("%s",cont);
                    if (strcmp(strlwr(cont),"no")==0)
                    {
                        break;
                    }
                    else
                    {
                        continue;
                    }
                }
            }
            else{

            int user_count;
            struct user_details* records = read_user(&user_count);

            int user_index = username_check(username, records, user_count);
            if (user_index != -1)
            {
                printf("Enter the password: ");
                scanf("%s", password);

                if (password_check(password, records, user_count))
                {
                    //printf("Login successful\nWelcome, %s!!\n",records[user_index].name);
                    free(records);
                    return user_index;
                }
                else
                {
                    char change[30];
                    printf("Incorrect password!\n");
                    printf("Forgot password? ");
                    scanf("%s", change);
                    if (strcmp(strlwr(change), "yes") == 0)
                    {
                        forgot_passwd();
                        continue;
                    }
                    else
                    {
                        continue;
                    }
                }
            }
            else
            {
                printf("\t\tIncorrect username!(*_*)... Try again\n");
                continue;
            }
            free(records);
            break;
        }
    }
    else if (strcmp(strlwr(login_reply), "signup") == 0)
        {
            create_account();
            continue;
        }
        else
        {
            printf("\t\tIncorrect input! Try again\n");
        }
    }
    return 0;
}



