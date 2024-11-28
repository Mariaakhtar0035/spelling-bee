#include <stdlib.h>
#include <stdio.h>

int processArgs(int argc, char *argv);
void printBoard();
void *printLogo();
void printHome();
int homeScreen();
void printRules();
void help();

// Functions from spellingbee.c
int processArgs(int, char *);

// Functions from letter_generation.c
void generate_letters(char *, int);

// Functions from word_validation.c
int wordValidation(char [], char []);