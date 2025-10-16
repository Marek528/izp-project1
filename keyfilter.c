#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// constants
#define MAX_LINE_LENGTH 200
#define MAX_ADDRESSES 128
#define SUPPORTED_ARG_COUNT 2

#define UPPERCASE_START 65
#define UPPERCASE_END 90
#define LOWECASE_START 97
#define LOWERCASE_END 122
#define TO_UPPER_DIFF 32

// stores the results of searching addresses by prefix
struct search_result_t
{
    bool exact_match;                           // true if an exact match was found
    char exact_match_address[MAX_LINE_LENGTH];  // address that exactly matches the prefix
    int match_count;                            // total number of addresses starting with the prefix
    char found_address[MAX_LINE_LENGTH];        // the first matching address (if no exact match exists)
    char available_chars[MAX_ADDRESSES];          // list of next possible characters after the prefix
    int idx_available_chars;                      // current length of available_chars array
};

// prototypes
void process_addresses(char *prefix, struct search_result_t *results);
void store_matching_address(char *address, char *prefix, struct search_result_t *results);
void print_results(struct search_result_t *results);

void string_to_uppercase(char *string);
bool starts_with(char *string, char *prefix);
void append_to_array(char *available_chars, char char_to_check, int *idx_available_chars);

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
    if (argc == SUPPORTED_ARG_COUNT)
    {
        prefix = argv[1];
    }
    string_to_uppercase(prefix);

    struct search_result_t results = {0};
    process_addresses(prefix, &results);
    print_results(&results);

    return EXIT_SUCCESS;
}

void process_addresses(char *prefix, struct search_result_t *results)
{
    char address[MAX_LINE_LENGTH];

    while (fgets(address, sizeof(address), stdin) != NULL)
    {
        address[strcspn(address, "\n")] = '\0';

        string_to_uppercase(address);

        store_matching_address(address, prefix, results);
    }

    // setting last char in arr to '\0', so when printing string,
    // it won't print something from address --> NOTE: rewrite pls
    results->available_chars[results->idx_available_chars] = '\0';

    chars_to_alphabetical_order(results->available_chars, results->idx_available_chars);
}

void store_matching_address(char *address, char *prefix, struct search_result_t *results)
{
    char next_char;

    if (starts_with(address, prefix))
    {
        strcpy(results->found_address, address);

        // check if it's exact match
        if (mystrlen(address) == mystrlen(prefix))
        {
            results->exact_match = true;
            strcpy(results->exact_match_address, address);
        }
        else if (mystrlen(address) > mystrlen(prefix))
        {
            // if there are more chars after prefix -> store them in array
            next_char = address[mystrlen(prefix)];
            append_to_array(results->available_chars, next_char, &results->idx_available_chars);
        }

        results->match_count++;
    }
}

void print_results(struct search_result_t *results)
{
    if (results->match_count == 0)
    {
        printf("Not found\n");
    }
    else if (results->match_count == 1)
    {
        if (results->exact_match)
        {
            printf("Found: %s\n", results->exact_match_address);
        }
        else
        {
            printf("Found: %s\n", results->found_address);
        }
    }
    else if (results->match_count > 1 && !results->exact_match)
    {
        printf("Enable: %s\n", results->available_chars);
    }
    else if (results->exact_match && results->idx_available_chars > 0)
    {
        printf("Found: %s\n", results->exact_match_address);
        printf("Enable: %s\n", results->available_chars);
    }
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
    if (letter >= UPPERCASE_START && letter <= UPPERCASE_END)
    {
        return letter;
    }
    else if (letter >= LOWECASE_START && letter <= LOWERCASE_END)
    {
        return letter - TO_UPPER_DIFF;
    }

    return letter;
}

/**
 * Checks if string (address) starts with provided prefix.
 *
 * @param string: Provided string (address) to check
 * @param prefix: Potential substring of the given string (address)
 *
 * @returns: true if string starts with prefix, false if prefix is longer
 *           than string or at least one char is not the same
 */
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

/**
 * Appends provided character to provided array, if it's not already there.
 *
 * @param available_chars:      Array of next available characters in address
 * @param char_to_check:        Character to check with the array
 * @param idx_available_chars:  Pointer to the length of the available_chars array
 */ 
void append_to_array(char *available_chars, char char_to_check, int *idx_available_chars)
{
    if (!strchr(available_chars, char_to_check))
    {
        available_chars[*idx_available_chars] = char_to_check;
        *idx_available_chars += 1;
    }
}

/**
 * Swaps the values of two characters.
 *
 * Helper function for sorting algorithms.
 *
 * @param x_ptr: Pointer to the first character
 * @param y_ptr: Pointer to the second character
 */
void swap(char *x_ptr, char *y_ptr)
{
    char temp = *x_ptr;
    *x_ptr = *y_ptr;
    *y_ptr = temp;
}

/**
 * Sorts characters from smallest to largest based on their ASCII values.
 *
 * Uses bubble sort algorithm.
 *
 * @param letters:          Unsorted array
 * @param size_of_letters:  Size of the letters array
 */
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

/**
 * Gets size/length of provided string (array of chars).
 *
 * @param string: Array of chars to find length
 *
 * @returns: Count of characters in string/array
 */
int mystrlen(const char *string)
{
    int count = 0;
    while (string[count] != '\0')
    {
        count++;
    }

    return count;
}
