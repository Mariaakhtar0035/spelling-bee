#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "spellingbee.h"

#define MAX_LEN 20
#define TEST_LEADERBOARD_FILEPATH "test_leaderboard.txt"
#define TEST_ALTERED_LEADERBOARD_FILEPATH "test_altered_leaderboard.txt"


/* check_pass
 *
 * Prints whether the test case passed or failed.
 */
int check_pass(int result, int number) {
    if (result == 1) {
        printf("\nTest Case #%d Failed\n", number);
    }
    else {
        printf("\nTest Case #%d Passed\n", number);
    }
}

/* test_generate_letters
 *
 * Tests the `generate_letters` function to ensure it generates valid output.
 */
int test_generate_letters() {

    printf("\nTesting Generate Letters function...");
    int result;

    char letter_array[MAX_LEN]; // Array to hold the random letters

    result = generate_letters(letter_array);
    check_pass(result, 1);
}

/* test_word_validation
 *
 * Tests the `wordValidation` function using various edge cases.
 */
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

/* test_game_logic
 *
 * Tests the `playGame` function to ensure game logic works as intended.
 */
int test_game_logic() {
    printf("\nTesting Game Logic function...\n");
    int result; 
    char letter_array[] = "aurited";
    result = playGame(letter_array);
    check_pass(result, 1);
}

/* test_interface
 *
 * Tests the home screen interface function.
 */
int test_interface() {
    printf("\nTesting Interface...\n");
    int result; 
    char letter_array[] = "aurited";
    result = homeScreen(letter_array);
    check_pass(result, 1);
    }

/* getGuess
 *
 * Mock function to simulate user guesses for testing.
 */
char *getGuess() {
    static int callCount = 0;
    char *mockGuesses[] = {
        "raid", "tire", "tire", "rude", "d", 
        "vd", "--help", "q", "--rules", "q", "hi", "hey", "hello", "goodbye"
    };

    if (callCount >= 14) {
        printf("No more guesses available\n");
        exit(EXIT_SUCCESS);
    }

    return mockGuesses[callCount++];
}

/* getInput
 *
 * Mock function to simulate user input for testing.
 */
char *getInput() {
    static int callCount = 0;
    char *mockInputs[] = {
        "1", "the", "quick", "brown", "fox", "jumped", "over", "a", "lazy", "dog", "fun", "yay", "2", "q", "3", "q", "4"
            };
    return mockInputs[callCount++];
}

/**
 * Test if two integer outputs are identical.
 */
int test_int_output(int tc, int expected, int actual) {
    if (expected == actual) {
        printf("\nTest Case #%d Passed", tc);
        return 0;
    } 
    else {
        printf("\nTest Case #%d Failed.\nExpected: %d Actual: %d", tc, expected, actual);
        return 1;
    }
}
/**
 * Test if two int array outputs are identical.
 */
int test_int_array_output(int tc, int expected[LEADERBOARD_POSITIONS], int actual[LEADERBOARD_POSITIONS]) {
    for (int i = 0; i < LEADERBOARD_POSITIONS; i++) {
        if (expected[i] != actual[i]) {
            printf("\nTest case #%d failed at index %d.\nExpected: %d Actual: %d", tc, i, expected[i], actual[i]);
            return 1;
        }
    }
    printf("\nTest case #%d passed.", tc);
    return 0;
}

/**
 * Test if two char array outputs are identical.
 */
int test_char_array_output(int tc, char expected[LEADERBOARD_POSITIONS][INITIALS_MAXLEN], char actual[LEADERBOARD_POSITIONS][INITIALS_MAXLEN]) {
    for (int i = 0; i < LEADERBOARD_POSITIONS; i++) {
        if (strcmp(expected[i], actual[i]) == 0) {
            printf("\nTest case #%d failed at index %d.\nExpected: %s Actual: %s", tc, i, expected[i], actual[i]);
            return 1;
        }
    }
    printf("\nTest case #%d passed.", tc);
    return 0;
}

void rewrite_test_leaderboard(char initials[LEADERBOARD_POSITIONS][INITIALS_MAXLEN], int scores[LEADERBOARD_POSITIONS]) {
    FILE *leaderboard = fopen(TEST_LEADERBOARD_FILEPATH, "w"); //Open for writing
    for (int i = 0; i < LEADERBOARD_POSITIONS; i++) {
        fprintf(leaderboard, "%c%c%c %d\n", initials[i][0], initials[i][1], initials[i][2], scores[i]);
    }
    fclose(leaderboard);
}

/**
 * Test script for functions in highscores.c
 */
void test_highscores() {
    int result;
    char initials[LEADERBOARD_POSITIONS][INITIALS_MAXLEN];
    int scores[LEADERBOARD_POSITIONS];
    char altered_initials[LEADERBOARD_POSITIONS][INITIALS_MAXLEN];
    int altered_scores[LEADERBOARD_POSITIONS];

    char expected_initials[LEADERBOARD_POSITIONS][INITIALS_MAXLEN] = {"ROS", "AKS", "MAR", "SUZ", "MAR"};
    int expected_scores[LEADERBOARD_POSITIONS] = {100, 90, 80, 75, 60};
    rewrite_test_leaderboard(expected_initials, expected_scores);

    printf("\nTesting printBoard:");
    result = printLeaderboard(TEST_LEADERBOARD_FILEPATH);
    check_pass(result, 8);

    printf("\nTesting getHighScore:");
    int expected_highscore = 100;
    result = getHighScore(TEST_LEADERBOARD_FILEPATH);
    test_int_output(9, expected_highscore, result);
    
    printf("\n\nTesting getMinimumForLeaderboard:");
    int expected_minimum = 60;
    result = getMinimumForLeaderboard(TEST_LEADERBOARD_FILEPATH);
    test_int_output(10, expected_minimum, result);

    printf("\n\nTesting getScores:");
    getScores(scores, TEST_LEADERBOARD_FILEPATH);
    test_int_array_output(11, expected_scores, scores);

    printf("\n\nTesting getInitials:");
    getInitials(initials, TEST_LEADERBOARD_FILEPATH);
    test_char_array_output(12, expected_initials, initials);

    printf("\n\nTesting addHighScore: ");
    char newInitial[INITIALS_MAXLEN] = "ENG";
    char newScore = 85;
    addHighScore(newInitial, newScore, TEST_LEADERBOARD_FILEPATH);
    
    // Get the new ACTUAL leaderboard data.
    getInitials(initials, TEST_LEADERBOARD_FILEPATH);
    getScores(scores, TEST_LEADERBOARD_FILEPATH);

    // Get the new EXPECTED leaderboard data.
    getInitials(altered_initials, TEST_ALTERED_LEADERBOARD_FILEPATH);
    getScores(altered_scores, TEST_ALTERED_LEADERBOARD_FILEPATH);

    test_char_array_output(13, altered_initials, initials);
    test_int_array_output(14, altered_scores, scores);

    printf("\n");
}

/* Main function
 *
 * Executes all test cases.
 */
int main() {

    test_generate_letters(); 
    test_word_validation();
    test_highscores();
    test_game_logic();
    test_interface();

    return 0;
}




