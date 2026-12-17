#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sodium.h>

#define FILE_NAME "users.txt"
#define MAX 100
#define HASH_MAX 256

int readInput(char str[], int size)
{
    int ch;

    if (fgets(str, size, stdin) == NULL)
        return 0;

    size_t len = strlen(str);

    if (len > 0 && str[len - 1] == '\n')
    {
        str[len - 1] = '\0';
    }
    else if (!feof(stdin))
    {
        while ((ch = getchar()) != '\n' && ch != EOF);
        return 0;
    }

    if (str[0] == '\0' || strpbrk(str, " \t\r") != NULL)
        return 0;

    return 1;
}

int userExists(char username[])
{
    FILE *fp;
    char fileUser[MAX];
    char fileHash[HASH_MAX];

    fp = fopen(FILE_NAME, "r");

    if (fp == NULL)
        return 0;

    while (fscanf(fp, "%99s %255s",fileUser, fileHash) == 2)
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
    char hash[crypto_pwhash_STRBYTES];

    printf("\nEnter new username: ");

    if (!readInput(username, MAX))
    {
        printf("Invalid username!\n");
        return 0;
    }

    if (userExists(username))
    {
        printf("Username already exists!\n");
        return 0;
    }

    printf("Enter password: ");

    if (!readInput(password, MAX))
    {
        printf("Invalid password!\n");
        return 0;
    }

    if (crypto_pwhash_str(hash, password, strlen(password), crypto_pwhash_OPSLIMIT_INTERACTIVE, crypto_pwhash_MEMLIMIT_INTERACTIVE) != 0)
    {
        sodium_memzero(password, sizeof(password));
        printf("Password hashing failed!\n");
        return 0;
    }

    sodium_memzero(password, sizeof(password));

    fp = fopen(FILE_NAME, "a");

    if (fp == NULL)
    {
        printf("Error opening file!\n");
        return 0;
    }

    if (fprintf(fp, "%s %s\n", username, hash) < 0)
    {
        printf("Error saving user!\n");
        fclose(fp);
        return 0;
    }

    if (fclose(fp) != 0)
    {
        printf("Error closing file!\n");
        return 0;
    }

    printf("\nRegistration successful!\n");
    return 1;
}

int loginUser()
{
    FILE *fp;
    char username[MAX], password[MAX];
    char fileUser[MAX], fileHash[HASH_MAX];
    int found = 0;

    printf("\nEnter username: ");

    if (!readInput(username, MAX))
    {
        printf("Invalid username!\n");
        return 0;
    }

    printf("Enter password: ");

    if (!readInput(password, MAX))
    {
        printf("Invalid password!\n");
        return 0;
    }

    fp = fopen(FILE_NAME, "r");

    if (fp == NULL)
    {
        sodium_memzero(password, sizeof(password));
        printf("No users registered yet.\n");
        return 0;
    }

    while (fscanf(fp, "%99s %255s", fileUser, fileHash) == 2)
    {
        if (strcmp(username, fileUser) == 0)
        {
            if (crypto_pwhash_str_verify(fileHash, password, strlen(password)) == 0)
            {
                found = 1;
            }
            break;
        }
    }

    fclose(fp);
    sodium_memzero(password, sizeof(password));

    if (found)
    {
        printf("\nLogin successful!\n");
        return 1;
    }

    printf("\nInvalid username or password!\n");
    return 0;
}

int userauthentication()
{
    int choice;
    int ch;
    char input[20];
    char extra;

    if (sodium_init() < 0)
    {
        printf("Failed to initialize encryption library!\n");
        return 0;
    }

    while (1)
    {
        printf("\n--- User Authentication System ---\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter choice: ");

        if (fgets(input, sizeof(input), stdin) == NULL)
            return 0;

        if (strchr(input, '\n') == NULL && !feof(stdin))
        {
            while ((ch = getchar()) != '\n' && ch != EOF);

            printf("Invalid input!\n");

            if (ch == EOF)
                return 0;

            continue;
        }

        if (sscanf(input, " %d %c", &choice, &extra) != 1)
        {
            printf("Invalid input!\n");
            continue;
        }

        switch (choice)
        {
            case 1:
                if (registerUser() == 1)
                    return 1;
                break;

            case 2:
                if (loginUser() == 1)
                    return 1;
                break;

            case 3:
                printf("\nExiting...\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}
