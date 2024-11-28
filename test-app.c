#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "spellingbee.h"

#define MAX_LEN 20

int check_pass(int result) {
    if (result == 0) {
        printf("Test Passed\n");
    }
    else {
        printf("Test Failed\n");
    }

}

int test_generate_letters() {
    char letter_array[MAX_LEN]; // Array to hold the random letters

    generate_letters(letter_array);

     // Check if letters is not empty
    if (strlen(letter_array) == 0) {
        printf("Test failed: letters array is empty.\n");
        return 1; // Test failed
    }
    // Check if letters contains exactly 7 characters
    else if (strlen(letter_array) != 7) {
        printf("Test failed: letters does not contain exactly 7 characters. Got %lu characters.\n", strlen(letter_array));
        return 1; // Test failed
    }
    else {
        printf("Test passed: Valid letters array generated (%s).\n", letter_array);
        return 1; // Test passed
    }
}

void test_word_validation() {
    char scramble[] = "aurited"; // Example scramble
    char validWord[] = "diet";   // Example valid word
    char empty[] = ""; // Empty string
    char nonsense[] = "ttttddddaaaaeeeiii"; // Words in the scramble, but not a word
    char invalidWord[] = "xyz";  // Word with letters not in scramble
    char noCenter[] = "read";    // Word missing the center letter ('i')
    char wrongLetters[] = "cool"; // Valid word but doesn't include letters in scramble
    char dictionaryWord[] = "bed"; // Word present in valid_words.txt (must match an entry)


    int result;

     // Test valid word
    result = wordValidation(validWord, scramble);
    check_pass(result);

    result = wordValidation(empty, scramble);
    check_pass(result);
    
    result = wordValidation(nonsense, scramble);
    check_pass(result);

    result = wordValidation(invalidWord, scramble);
    check_pass(result);

    result = wordValidation(noCenter, scramble);
    check_pass(result);

    result = wordValidation(wrongLetters, scramble);
    check_pass(result);

    result = wordValidation(dictionaryWord, scramble);
    check_pass(result);

    
}

void test_interface() {

}


int main() {

    test_generate_letters(); // Run the test
    test_word_validation();


    return 0;
}




