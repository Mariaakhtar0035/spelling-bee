#include <stdlib.h>
#include <stdio.h>

#define LEADERBOARD_POSITIONS 5
#define INITIALS_MAXLEN 3
#define LEADERBOARD_FILEPATH "leaderboard.txt"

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

// Functions from game_logic.c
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
FILE *getLeaderboard(char *);
void getScores(int [LEADERBOARD_POSITIONS], char *);
int processScore(char [LEADERBOARD_POSITIONS]);
void getInitials(char [LEADERBOARD_POSITIONS][INITIALS_MAXLEN], char *);
void processInitial(char *);
int getHighScore(char *);
int getMinimumForLeaderboard(char *);
int printLeaderboard(char *);
void addHighScore(char *, int, char *);