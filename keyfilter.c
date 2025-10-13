#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// constants
#define MAX_LINE_LENGTH 200
#define MAX_ADDRESSES 60
#define SUPPORTED_ARG_COUNT 2

// functions
void string_to_uppercase(char *string);
bool starts_with(char *string, char *prefix);
void append_to_array(char *avaible_chars, char char_to_check, int *idx_avaible_chars);

bool is_uppercase(int letter);
int char_to_uppercase(int letter);

void swap(char *x_ptr, char *y_ptr);
void chars_to_alphabetical_order(char *letters, int size);
int mystrlen(const char *string);

int main(int argc, char *argv[])
{
    if (argc > SUPPORTED_ARG_COUNT)
    {
        fprintf(stderr, "Error: Wrong amount of arguments: %d, should be: 1 or 2\n", argc);
        return EXIT_FAILURE;
    }

    // getting prefix from argument
    char *prefix = "";
    if (argc == 2)
    {
        prefix = argv[1];
    }

    string_to_uppercase(prefix);

    char address[MAX_LINE_LENGTH];
    char avaible_chars[MAX_ADDRESSES];

    bool exact_match = false;
    char exact_match_address[MAX_LINE_LENGTH];
    char found_address[MAX_LINE_LENGTH];

    int match_count = 0;
    int idx_avaible_chars = 0;
    char next_char;

    while (fgets(address, sizeof(address), stdin) != NULL)
    {
        address[strcspn(address, "\n")] = '\0';

        string_to_uppercase(address);

        if (starts_with(address, prefix))
        {
            strcpy(found_address, address);
            // printf("address: %s starts with %s ? ans: %d\n", address, prefix, starts_with(address, prefix));

            // check if it's exact match
            if (mystrlen(address) == mystrlen(prefix))
            {
                exact_match = true;
                strcpy(exact_match_address, address);
            }
            else if (mystrlen(address) > mystrlen(prefix))
            {
                // if there are more chars after prefix
                next_char = address[mystrlen(prefix)];
                append_to_array(avaible_chars, next_char, &idx_avaible_chars);
            }

            match_count++;
        }
    }

    avaible_chars[idx_avaible_chars] = '\0';

    chars_to_alphabetical_order(avaible_chars, idx_avaible_chars);

    if (match_count == 0)
    {
        printf("Not found\n");
    }
    else if (match_count == 1 && exact_match)
    {
        printf("Found: %s\n", exact_match_address);
    }
    else if (match_count == 1)
    {
        printf("Found: %s\n", found_address);
    }
    else if (match_count > 1 && !exact_match)
    {
        printf("Enable: %s\n", avaible_chars);
    }
    else if (exact_match && idx_avaible_chars > 0)
    {
        printf("Found: %s\n", exact_match_address);
        printf("Enable: %s\n", avaible_chars);
    }

    return EXIT_SUCCESS;
}

void string_to_uppercase(char *string)
{
    for (int i = 0; i < mystrlen(string); i++)
    {
        string[i] = char_to_uppercase(string[i]);
    }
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

    return letter;
}

bool is_uppercase(int letter)
{
    return letter <= 90 && letter >= 65;
}

bool starts_with(char *string, char *prefix)
{
    for (int i = 0; i < mystrlen(prefix); i++)
    {
        if (string[i] == '\0')
        {
            return false;
        }
        else if (string[i] != prefix[i])
        {
            return false;
        }
    }

    return true;
}

void append_to_array(char *avaible_chars, char char_to_check, int *idx_avaible_chars)
{
    if (!strchr(avaible_chars, char_to_check))
    {
        avaible_chars[*idx_avaible_chars] = char_to_check;
        *idx_avaible_chars += 1;
    }
}

void swap(char *x_ptr, char *y_ptr)
{
    char temp = *x_ptr;
    *x_ptr = *y_ptr;
    *y_ptr = temp;
}

void chars_to_alphabetical_order(char *letters, int size_of_letters)
{
    bool swapped;
    for (int i = 0; i < size_of_letters - 1; i++)
    {
        swapped = false;
        for (int j = 0; j < size_of_letters - i - 1; j++)
        { 
            if (letters[j] > letters[j+1])
            {
                swap(&letters[j], &letters[j+1]);
                swapped = true;
            }
        }

        if (swapped == false)
        {
            break;
        }
    }
}

int mystrlen(const char *string)
{
    int count = 0;
    while (string[count] != '\0')
    {
        count++;
    }

    return count;
}
