#include <stdlib.h>
#include <stdio.h>

void printBoard();
void *printLogo();
void printHome();
int homeScreen(char *);
void printRules();
void help();

// Functions from spellingbee.c
int playGame(char *);

// Functions from letter_generation.c
void generate_letters(char *);

// Functions from word_validation.c
int wordValidation(char [], char []);