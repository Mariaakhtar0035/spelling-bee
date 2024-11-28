
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "spellingbee.h"

// Function to generate random letters
void generate_letters(char *letter_array, int size) {
    // Range for the random letters index
    int min = 0, max = 24;

    // Create list of possible letters excluding S (Plural words are not allowed)
    char letters[] = "ABCDEFGHIJKLMNOPQRTUVWXYZ";

    for (int i = 0; i < size; i++) {
        int rand_num = rand() % (max - min + 1) + min; 
        letter_array[i] = letters[rand_num];         
    }

}