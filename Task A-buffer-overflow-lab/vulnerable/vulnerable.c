#include <stdio.h>

int main(void)
{
    char username[8];
    int accessLevel = 0;

    printf("===== User Access Control System =====\n");

    printf("Enter username: ");

    if (scanf("%s", username) != 1)
    {
        printf("Error: Unable to read username.\n");
        return 1;
    }

    printf("\nUsername: %s\n", username);
    printf("Access Level: %d\n", accessLevel);

    if (accessLevel == 1)
    {
        printf("Administrator access granted.\n");
    }
    else
    {
        printf("Administrator access denied.\n");
    }

    return 0;
}