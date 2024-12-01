#include <stdlib.h>
#include <stdio.h>

#define LEADERBOARD_POSITIONS 5

// Functions from interface.c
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
void *timerThread(void* args);
int playGame(char *);
int checkForFlags(char *);
int checkRepInput(char *, int, char **);
void addGuess(char *, int, char ***);
int notStringInput(char []);

// Functions from letter_generation.c
int generate_letters(char *);

// Functions from word_validation.c
int wordValidation(char [], char []);

//Functions from highscores.c
FILE *getLeaderboard();
void getScores(int [LEADERBOARD_POSITIONS]);
int processScore(char *);
void getInitials(char **);
void processInitial(char *);
int getHighScore();
int getMinimumForLeaderboard();
void printLeaderboard();
void addHighScore(char *, int);