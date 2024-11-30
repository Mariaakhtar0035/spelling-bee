#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "spellingbee.h"

/** getLeaderBoard
 *
 * Get the leaderboard file.
 */
FILE *getLeaderboard() {
    FILE *leaderboard_file = fopen("leaderboard.txt", "r");
    if (leaderboard_file == NULL) return NULL;
    return leaderboard_file;
}

/** getScores
 *
 * Return an integer array with the top scores.
 */
void getScores(int scores[LEADERBOARD_POSITIONS]) {
    FILE *leaderboard_file = getLeaderboard();
    int currentScore;
    char line[50];

    for (int i = 0; fgets(line, sizeof(line), leaderboard_file) != NULL; i++) {
        currentScore = processScore(line);
        scores[i] = currentScore;
    }
}

/** processScore
 *
 * Process a line from highscores.txt. Read the numerical score.
 */
int processScore(char *line) {
    int score;
    char *start;
    for (start = line; start < line + strlen(line); (start)++) {
        //move pointer to where number begins
        score = atoi(start);
        if (score != 0) {
            break;
        }
    }
    return atoi(start); 
}

/** getHighScore
 *
 * Read the file and return the top score.
 */
int getHighScore() {
    int scores[LEADERBOARD_POSITIONS];
    getScores(scores);
    return scores[0];
}

/** getMinimumForLeaderboard
 *
 * Return the minimum score required to make the leaderboard.
 */
int getMinimumForLeaderboard() {
    int scores[LEADERBOARD_POSITIONS];
    getScores(scores);
    return scores[LEADERBOARD_POSITIONS-1];
}

/** prinLeaderBoard
 *
 * Read the leaderboard file and print the leaderboard.
 */
void printLeaderboard() {
    FILE *leaderboard_file = getLeaderboard();
    
    puts("LEADERBOARD: ");
    char line[50];
    for (int place = 1; fgets(line, sizeof(line), leaderboard_file) != NULL; place++) {
        printf("#%d - ", place);
        printf("%s", line);
    }

    // For testing. Can we get integer forms of the highest and lowest scores?
    printf("\nHIGHEST %d", getHighScore());
    printf("\nLOWEST %d", getMinimumForLeaderboard());
}