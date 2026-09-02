#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FILE_NAME "users.txt"
#define MAX 100
int userExists(char username[])
{
    FILE *fp;
    char fileUser[MAX], filePass[MAX];

    fp = fopen(FILE_NAME, "r");
    if (fp == NULL)
    {
        return 0;
    }
    while (fscanf(fp, "%s %s", fileUser, filePass) != EOF)
    {
        if (strcmp(username, fileUser) == 0)
        {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}
int registerUser()
{
    FILE *fp;
    char username[MAX], password[MAX];
    printf("Enter new username: ");
    scanf("%s", username);
    if (userExists(username))
    {
        printf("Username already exists!\n");
        return 0;
    }
    printf("Enter password: ");
    scanf("%s", password);
    fp = fopen(FILE_NAME, "a");
    if (fp == NULL)
    {
        printf("Error opening file!\n");
        return 0;
    }
    fprintf(fp, "%s %s\n", username, password);
    fclose(fp);
    printf("Registration successful!\n");
return 1;
}
int loginUser()
{
    FILE *fp;
    char username[MAX], password[MAX];
    char fileUser[MAX], filePass[MAX];
    int found = 0;
    printf("Enter username: ");
    scanf("%s", username);
    printf("Enter password: ");
    scanf("%s", password);
    fp = fopen(FILE_NAME, "r");
    if (fp == NULL)
    {
        printf("No users registered yet.\n");
        return 0;
    }
    while (fscanf(fp, "%s %s", fileUser, filePass) != EOF)
    {
        if (strcmp(username, fileUser) == 0 && strcmp(password, filePass) == 0)
        {
            found = 1;
            break;
        }
    }
    fclose(fp);
    if (found)
     {
        printf("Login successful!\n");
        return 1;
     }
    else
     {
        printf("Invalid username or password!\n");
        return 0;
     }
}
int userauthentication()
{
    int choice,c=0,a=1,t;
    while (a)
    {
        printf("\n--- User Authentication System ---\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
            case 1:
                t = registerUser();
                if(t == 1)
                c = 1;
                break;
            case 2:
                t = loginUser();
                if(t == 1)
                c = 1;
                break;
            case 3:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    if(c == 1)
    a=0;
    }
    return c;
}