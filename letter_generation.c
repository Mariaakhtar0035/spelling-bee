
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "spellingbee.h"

#define MAX_LINES 7179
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
 */
int generate_letters(char *letter_array) {
    char data[MAX_LINES][MAX_LEN]; 

    FILE *file = fopen("seven_letter_words.txt", "r");
    // if (file == NULL) {
    //     printf("Error opening file.\n");
    //     exit(1);
    // }

    // Read each line from the file until the maximum number of lines or EOF is reached
    int line = 0;
    while (line < MAX_LINES && fgets(data[line], MAX_LEN, file) != NULL) {
      data[line][strcspn(data[line], "\n")] = '\0';
        line++;
    }
    fclose(file);

    // Select a random line index and copy the word to letter_array
    if (line > 0) {
        int rand_num = rand() % line; 
        strcpy(letter_array, data[rand_num]);
    }

    // Verify that the selected word is exactly 7 letters long
    if (strlen(letter_array) == 7) {
        return 0; 
    } 

}


