#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// constants
#define MAX_LINE_LENGTH 200
#define MAX_ADDRESSES 60

// functions
void find_next_avaible_chars(char address[], int pos_address, char *avaible_chars, char arg[]);
int find_suitable_address(char address[], int argc, char argv[], char *avaible_chars);
bool does_string_starts_with_arg(int pos_address, char arg[], char address[]);
bool is_uppercase(int letter);
int char_to_uppercase(int letter);
void chars_to_alphabetical_order(char letters[]);

int main(int argc, char *argv[])
{
    if (argc > 2)
    {
        fprintf(stderr, "Error: Wrong amount of arguments: %d, should be: 1 or 2\n", argc);
        return EXIT_FAILURE;
    }

    char address[MAX_LINE_LENGTH];
    char avaible_chars[MAX_ADDRESSES];
    int input = 0;
    int position = 0;

    while ((input = getchar()) != EOF)
    {
        if (input == '\n' || position == MAX_LINE_LENGTH - 1)
        {
            address[position] = '\0';
            find_suitable_address(address, argc, argv[1], avaible_chars);
            chars_to_alphabetical_order(avaible_chars);
            position = 0;
        }
        else
        {
            address[position] = input;
            position++;
        }
    }

    return 0;
}

void find_next_avaible_chars(char address[], int pos_address, char *avaible_chars, char arg[])
{
    char char_to_check = char_to_uppercase(address[pos_address]);
    int idx = 0;
    bool is_address_valid = false;

    if (pos_address != 0)
    {
        is_address_valid = does_string_starts_with_arg(pos_address, arg, address);
    }
    else
    {
        if (!strchr(avaible_chars, char_to_check))
        {
            avaible_chars[idx] = char_to_check;
            idx++;
            printf("avaible char: %c\n", char_to_check);
        }
    }

    if (is_address_valid)
    {
        if (!strchr(avaible_chars, char_to_check))
        {
            avaible_chars[idx] = char_to_check;
            idx++;
            printf("avaible char: %c\n", char_to_check);
        }
    }
}

int find_suitable_address(char address[], int argc, char argv[], char *avaible_chars)
{
    if (argc == 1)
    {
        find_next_avaible_chars(address, 0, avaible_chars, NULL);
    }
    else 
    {
        find_next_avaible_chars(address, strlen(argv), avaible_chars, argv);
    }

    chars_to_alphabetical_order(avaible_chars);

    return 0;
}

bool does_string_starts_with_arg(int pos_address, char arg[], char address[])
{
    int count_valid_chars = 0;
    char uppercase_arg;
    char uppercase_address;

    for (int i = 0; i < pos_address; i++)
    {
        uppercase_arg = char_to_uppercase(arg[i]);
        uppercase_address = char_to_uppercase(address[i]);

        if (uppercase_arg == uppercase_address)
        {
            count_valid_chars++;
        }
    }

    if (count_valid_chars == pos_address)
    {
        return true;
    }

    return false;
}

bool is_uppercase(int letter)
{
    return letter <= 90 && letter >= 65;
}

int char_to_uppercase(int letter)
{
    if (is_uppercase(letter))
    {
        return letter;
    }
    else if (letter <= 122 && letter >= 97)
    {
        return letter - 32;
    }
    else
    {
        fprintf(stderr, "Error: wrong input, its not a letter!\n");
        return EXIT_FAILURE;
    }
}

void chars_to_alphabetical_order(char *letters)
{

}
