#include <stdlib.h>
#include <stdio.h>

void printBoard();
void *printLogo();
void printHome();
int homeScreen(char *);
void printRules();
void highScores();
void help();
void gameOver(int *);
char *getGuess();
char *getInput();

// Functions from spellingbee.c
int playGame(char *);
int checkForFlags(char *);
int checkRepInput(char *, int, char **);
void addGuess(char *, int, char ***);

// Functions from letter_generation.c
int generate_letters(char *);

// Functions from word_validation.c
int wordValidation(char [], char []);
