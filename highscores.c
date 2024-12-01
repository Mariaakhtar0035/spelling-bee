#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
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
    fclose(leaderboard_file);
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

/** getInitials
 *
 * Return a character array with the user's initials.
 */
void getInitials(char **initials) {
    FILE *leaderboard_file = getLeaderboard();
    char line[50];

    for (int i = 0; fgets(line, sizeof(line), leaderboard_file) != NULL; i++) {
        processInitial(line);
        initials[i] = line;
    }
    fclose(leaderboard_file);
}

/** processInitial
 *
 * Trims a line from the leaderboard file to contain just the initial.
 * Trims by placing the null character where the initial ends. 
 */
void processInitial(char *line) {
    char *start;
    for (start = line; start < line + strlen(line); start++) {
        if (*start == ' ') {
            *start = '\0';
            break;
        }
    }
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
    fclose(leaderboard_file);
}

/** addHighScore
 *
 * Add a new high score to the leaderboard.
 */
void addHighScore(char *initials, int score) {
    FILE *new_leaderboard = fopen("leaderboard.txt", "w");    

    bool written = false;
    int leaderboard_scores[LEADERBOARD_POSITIONS];
    getScores(leaderboard_scores);
    char **leaderboard_initials;
    getInitials(leaderboard_initials);

    for (int i = 0; i < LEADERBOARD_POSITIONS; i++) {
        if (score > leaderboard_scores[i] && written == false) {
            written = true;
            fprintf(new_leaderboard, "%s %d\n", initials, score);
            fprintf(new_leaderboard, "%s %d\n", leaderboard_initials[i], leaderboard_scores[i]);
            i++; // Account for the additional line that was printed.
        }
        else {
            fprintf(new_leaderboard, "%s %d\n", leaderboard_initials[i], leaderboard_scores[i]);
        } 
    }
    fclose(new_leaderboard);
}