#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "spellingbee.h"

#define MAX_LEN 20

int check_pass(int result) {
    if (result == 1) {
        printf("Test Failed\n");
    }
    else {
        printf("Test Passed\n");
    }

}

int test_generate_letters() {
    int result;

    char letter_array[MAX_LEN]; // Array to hold the random letters

    result = generate_letters(letter_array);
    check_pass(result);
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

int test_game_logic() {

    int result; 
    char letter_array[] = "aurited";
    result = playGame(letter_array);
    check_pass(result);
}

char *getGuess() {
    static int callCount = 0;
    char *mockGuesses[] = {
        "raid", "tire", "tire", "rude", "d", 
        "vd", "--help", "q", "--rules", "q", "hi", "hey", "hello", "goodbye"
    };
    return mockGuesses[callCount++];
}

void test_interface() {

}




int main() {

    test_generate_letters(); 
    test_word_validation();
    test_game_logic();


    return 0;
}




