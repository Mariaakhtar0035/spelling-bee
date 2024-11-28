
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "spellingbee.h"

#define MAX_LINES 7179
#define MAX_LEN 20


int generate_letters(char *letter_array) {
    char data[MAX_LINES][MAX_LEN]; 

    FILE *file = fopen("seven_letter_words.txt", "r");
    // if (file == NULL) {
    //     printf("Error opening file.\n");
    //     exit(1);
    // }

    int line = 0;
    while (line < MAX_LINES && fgets(data[line], MAX_LEN, file) != NULL) {
      data[line][strcspn(data[line], "\n")] = '\0';
        line++;
    }
    fclose(file);

    if (line > 0) {
        int rand_num = rand() % line; 
        strcpy(letter_array, data[rand_num]);
    }

    // Check if letters is not empty
    if (strlen(letter_array) == 7) {
        return 0; 
    } 

}


