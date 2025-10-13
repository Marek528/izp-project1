#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// constants
#define MAX_LINE_LENGTH 200
#define MAX_ADDRESSES 60
#define SUPPORTED_ARG_COUNT 2

// functions
void find_next_avaible_chars(char address[], int pos_address, char *avaible_chars, char arg[], int *idx_avaible_chars);
bool find_valid_address(char *address, int address_length, char *avaible_chars, char arg[]);
void append_to_array(char *avaible_chars, char char_to_check, int *idx_avaible_chars);
bool string_starts_with_arg(int pos_address, char arg[], char address[]);

bool is_uppercase(int letter);
int char_to_uppercase(int letter);
void print_string_to_uppercase(char *string);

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

    char address[MAX_LINE_LENGTH];
    char avaible_chars[MAX_ADDRESSES];
    int input = 0;
    int position = 0;
    int idx_avaible_chars = 0;
    
    bool found_address = false;

    while ((input = getchar()) != EOF)
    {
        if (input == '\n' || position == MAX_LINE_LENGTH - 1)
        {
            address[position] = '\0';

            if (argc == 1)
            {
                find_next_avaible_chars(address, 0, avaible_chars, NULL, &idx_avaible_chars);
            }
            else
            {
                find_next_avaible_chars(address, strlen(argv[1]), avaible_chars, argv[1], &idx_avaible_chars);
                found_address = find_valid_address(address, strlen(address), avaible_chars, argv[1]);
            }

            position = 0;
        }
        else
        {
            address[position] = input;
            position++;
        }
    }

    if (idx_avaible_chars == 0)
    {
        if (found_address)
        {
            printf("Not found\n");
        }
    }
    else
    {
        chars_to_alphabetical_order(avaible_chars, strlen(avaible_chars));

        printf("Enable: ");
        for (size_t i = 0; i < strlen(avaible_chars); i++)
        {
            printf("%c", avaible_chars[i]);
        }
        printf("\n");
    }

    return EXIT_SUCCESS;
}

void find_next_avaible_chars(char address[], int pos_address, char *avaible_chars, char arg[], int *idx_avaible_chars)
{
    char char_to_check = char_to_uppercase(address[pos_address]);
    bool is_address_valid = false;

    if (pos_address != 0)
    {
        is_address_valid = string_starts_with_arg(pos_address, arg, address);
    }
    else
    {
        append_to_array(avaible_chars, char_to_check, idx_avaible_chars);
    }

    if (is_address_valid)
    {
        append_to_array(avaible_chars, char_to_check, idx_avaible_chars);
    }
}

bool find_valid_address(char *address, int address_length, char *avaible_chars, char arg[])
{
    // need to check idx_avaible_chars if it's larger than 0

    


    // how many occurencies were there ??
    // if only one than print that -> !!! prob should do this in while loop !!!
    // 
    // if idx_avaible_chars is same as the length of the address
    // check every char with that two arrays and if every char is match than print FOUND
    bool found = false;

    // printf("LENGTH: %d\n", address_length);
    // printf("avai: %d\n", mystrlen(arg));

    char curr_address;
    char curr_avaible_char;

    if (mystrlen(arg) == address_length)
    {
        for (int i = 0; i < address_length; i++)
        {
            curr_address = char_to_uppercase(address[i]);
            curr_avaible_char = char_to_uppercase(avaible_chars[i]);

            // printf("ADRESS: %c\n", curr_address);
            // printf("CHAR: '%c'\n", avaible_chars[i]);

            if (avaible_chars[i] == (char) 0)
            {
                printf("Found: ");
                print_string_to_uppercase(address);
                printf("\n");

                return true;
            }

            if (curr_address == curr_avaible_char)
            {
               found = true; 
            }
        }
    }

    if (found)
    {
        printf("Found: ");
        print_string_to_uppercase(address);
        printf("\n");

        return true;
    }
    else
    {
        return found;
    }
}

void append_to_array(char *avaible_chars, char char_to_check, int *idx_avaible_chars)
{
    if (!strchr(avaible_chars, char_to_check))
    {
        avaible_chars[*idx_avaible_chars] = char_to_check;
        *idx_avaible_chars += 1;
        // printf("appended char: %c\n", char_to_check);
    }
}

// checks address with argument char by char and counts if matches chars
// -> then return true if its the same amount as provided
bool string_starts_with_arg(int pos_address, char arg[], char address[])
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

    return letter;
}

void print_string_to_uppercase(char *string)
{
    for (int i = 0; i < mystrlen(string); i++)
    {
        printf("%c", char_to_uppercase(string[i]));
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
