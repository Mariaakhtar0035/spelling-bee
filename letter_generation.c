
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "spellingbee.h"

#define MAX_LEN 20


/* generate_letters
 *
 * Parameters:
 * - char *letter_array: An array where the generated 7-letter word will be stored
 *
 * Reads from a file containing seven-letter words, selects one at random, and
 * stores it in the provided array. 
 *
 * Return:
 * - 0 if a valid seven-letter word was successfully stored in letter_array
 * - 1 if an error occurred
 */
int generate_letters(char *letter_array) {
    FILE *file = fopen("seven_letter_words.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    // Count the number of lines in the file
    int line_count = 0;
    char temp[MAX_LEN];
    while (fgets(temp, MAX_LEN, file) != NULL) {
        line_count++;
    }

    // Rewind the file to read the lines again
    rewind(file);

    // Allocate memory to store the words
    char **data = malloc(line_count * sizeof(char *));
    if (data == NULL) {
        printf("Memory allocation failed.\n");
        fclose(file);
        return 1;
    }

    // Read each line into the data array
    int line = 0;
    while (line < line_count && fgets(temp, MAX_LEN, file) != NULL) {
        temp[strcspn(temp, "\n")] = '\0'; // Remove newline character
        data[line] = malloc((strlen(temp) + 1) * sizeof(char));
        if (data[line] == NULL) {
            printf("Memory allocation failed.\n");
            fclose(file);
            return 1;
        }
        strcpy(data[line], temp);
        line++;
    }
    fclose(file);

    // Select a random line index and copy the word to letter_array
    if (line_count > 0) {
        int rand_num = rand() % line_count;
        strcpy(letter_array, data[rand_num]);
    }

    // Free allocated memory
    for (int i = 0; i < line_count; i++) {
        free(data[i]);
    }
    free(data);

    // Verify that the selected word is exactly 7 letters long
    if (strlen(letter_array) == 7) {
        return 0;
    }

    printf("Error: No valid 7-letter word found.\n");
    return 1;
}


