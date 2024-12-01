#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "spellingbee.h"

#define MAX_LEN 20

int check_pass(int result, int number) {
    if (result == 1) {
        printf("\nTest Case #%d Failed\n", number);
    }
    else {
        printf("\nTest Case #%d Passed\n", number);
    }

}

int test_generate_letters() {

    printf("\nTesting Generate Letters function...");
    int result;

    char letter_array[MAX_LEN]; // Array to hold the random letters

    result = generate_letters(letter_array);
    check_pass(result, 1);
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

    printf("\nTesting Word Validation function...");

     // Test valid word
    result = wordValidation(validWord, scramble);
    check_pass(result, 1);

    // Test an empty string (should be invalid)
    result = wordValidation(empty, scramble);
    check_pass(result, 2);
    
    // Test a valid word that is not in the dictionary (should be invalid)
    result = wordValidation(nonsense, scramble);
    check_pass(result, 3);

    // Test invalid word 
    result = wordValidation(invalidWord, scramble);
    check_pass(result, 4);

    // Test a word that is missing the center letter 
    result = wordValidation(noCenter, scramble);
    check_pass(result, 5);

    // Test a valid but doesn't include letters in scramble
    result = wordValidation(wrongLetters, scramble);
    check_pass(result, 6);

    // Test a word in the dictionary but not valid 
    result = wordValidation(dictionaryWord, scramble);
    check_pass(result, 7);

    
}

int test_game_logic() {
    printf("\nTesting Game Logic function...\n");
    int result; 
    char letter_array[] = "aurited";
    result = playGame(letter_array);
    check_pass(result, 1);
}

int test_interface() {
    printf("\nTesting Interface...\n");
    int result; 
    char letter_array[] = "aurited";
    result = homeScreen(letter_array);
    check_pass(result, 1);
    }

char *getGuess() {
    static int callCount = 0;
    char *mockGuesses[] = {
        "raid", "tire", "tire", "rude", "d", 
        "vd", "--help", "q", "--rules", "q", "hi", "hey", "hello", "goodbye"
    };

    if (callCount >= 14) {
        printf("No more guesses available\n");
        exit(EXIT_FAILURE);
    }

    return mockGuesses[callCount++];
}

char *getInput() {
    static int callCount = 0;
    char *mockInputs[] = {
        "1", "the", "quick", "brown", "fox", "jumped", "over", "a", "lazy", "dog", "fun", "yay", "2", "q", "3", "q", "4"
            };
    return mockInputs[callCount++];
}

int main() {

    test_generate_letters(); 
    test_word_validation();
    test_game_logic();
    test_interface();


    return 0;
}




