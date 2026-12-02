#include <stdio.h>
#include <string.h>

#define USERNAME_BUF_SIZE 8   /* usable payload is USERNAME_BUF_SIZE - 1 chars + NUL */

static int read_line(char *dest, size_t capacity)
{
    if (fgets(dest, (int)capacity, stdin) == NULL)
    {
        return 0;
    }

    size_t len = strlen(dest);

    if (len > 0 && dest[len - 1] == '\n')
    {
        dest[len - 1] = '\0';
    }
    else
    {
        /* Input was longer than the buffer: drain the rest of the line
         * so leftover characters don't corrupt the next read. */
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
        {
            /* discard */
        }
    }

    return 1;
}

int main(void)
{
    char username[USERNAME_BUF_SIZE];
    int accessLevel = 0;

    printf("===== User Access Control System =====\n");
    printf("Enter username: ");

    if (!read_line(username, sizeof(username)))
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