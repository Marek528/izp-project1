#include <stdio.h>

// constants
#define MAX_LENGTH 200
#define MAX_ADDRESSES 60

// functions
void custom_to_uppercase(int letter);
void chars_to_alphabetical_order(char letters[]);

int main(int argc, char *argv[])
{
    char addresses[MAX_ADDRESSES][MAX_LENGTH];

    int input = 0;
    int count_address = 0;
    int position = 0;

    while ((input = getchar()) != EOF && count_address < MAX_ADDRESSES)
    {
        if (input == '\n')
        {
            addresses[count_address][position] = '\0';
            count_address++;
            position = 0;
        }
        else if (position < MAX_LENGTH - 1)
        {
            addresses[count_address][position] = input;
            position++;
        }
    }

    for (int i = 0; i < count_address; i++)
    {
        printf("line %d: %s\n", i, addresses[i]);
    }

    printf("%d", argc);

    if (argc == 1)
    {
        // go through every single address
        // take the first (n) letter and store it to arr
        // check if its there and only after that store it
        // alphabetical order
    }

    return 0;
}

