#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "spellingbee.h"

/** getLeaderBoard
 *
 * Get the leaderboard file.
 * Return in the form of a file pointer.
 */
FILE *getLeaderboard(char *filepath) {
    FILE *leaderboard_file = fopen(filepath, "r");
    if (leaderboard_file == NULL) return NULL;
    return leaderboard_file;
}

/** getScores
 *
 * Return an integer array with the top scores.
 */
void getScores(int scores[LEADERBOARD_POSITIONS], char *filepath) {
    FILE *leaderboard_file = getLeaderboard(filepath); // Get a readable file pointer.
    int currentScore;
    char line[50];

    // Read lines from leaderboard one at a time.
    for (int i = 0; fgets(line, sizeof(line), leaderboard_file) != NULL; i++) {
        currentScore = processScore(line); // Get the int score from this line.
        scores[i] = currentScore; // Add to array.
    }
    fclose(leaderboard_file);
}

/** processScore
 *
 * Process a line from highscores.txt. Read the numerical score.
 * Return the score on this line in the form of an integer.
 */
int processScore(char *line) {
    int score;
    char *start;

    // Parse through each character in this line.
    for (start = line; start < line + strlen(line); (start)++) {
        //move pointer to where number begins
        score = atoi(start); // Attempt to convert this character to an integer.
        if (score != 0) { 
            break; // If conversion is successful, break.
        }
    }
    return atoi(start); // Pointer is now located at beginning of the integer. Convert the full number and exit.
}

/** getInitials
 *
 * Return a character array with the user's initials.
 */
void getInitials(char initials[LEADERBOARD_POSITIONS][INITIALS_MAXLEN], char *filepath) {
    FILE *leaderboard_file = getLeaderboard(filepath); // Get a readable leaderboard file.
    char line[50];

    // Parse through each line.
    for (int i = 0; fgets(line, sizeof(line), leaderboard_file) != NULL; i++) {
        // Parse through the first three characters of each line.
        for (int j = 0; j < INITIALS_MAXLEN; j++) {
            if (initials[i][j] == ' ') break; // If initials end.
            initials[i][j] = line[j]; // Add current character to storage array.
        }
    }
    fclose(leaderboard_file);
}

/** getHighScore
 *
 * Read the file and return the top score.
 */
int getHighScore(char *filepath) {
    int scores[LEADERBOARD_POSITIONS]; // Allocate memory.
    getScores(scores, filepath); 
    return scores[0]; // Return score at position 0.
}

/** getMinimumForLeaderboard
 *
 * Return the minimum score required to make the leaderboard.
 */
int getMinimumForLeaderboard(char *filepath) {
    int scores[LEADERBOARD_POSITIONS]; // Allocate memory.
    getScores(scores, filepath); 
    return scores[LEADERBOARD_POSITIONS-1]; // Return score at lowest leaderboard position.
}

/** prinLeaderBoard
 *
 * Read the leaderboard file and print the leaderboard.
 * Return 0 if test failure. 
 */
int printLeaderboard(char *filepath) {
    FILE *leaderboard_file = getLeaderboard(filepath);
    if (leaderboard_file == NULL) return 1; // If file fetching fails.
    
    puts("LEADERBOARD: ");
    char line[50];
    // Iterate through each line of the leaderboard file.
    for (int place = 1; fgets(line, sizeof(line), leaderboard_file) != NULL; place++) {
        // Print data.
        printf("#%d - ", place);
        printf("%s", line);
    }
    fclose(leaderboard_file);
    return 0;
}

/** addHighScore
 *
 * Add a new high score to the leaderboard.
 */
void addHighScore(char *initials, int score, char *filepath) {
    bool written = false; // Used to prevent adding a new score to the leaderboard twice.

    // Get the previously stored leaderboard scores and initials.
    int leaderboard_scores[LEADERBOARD_POSITIONS];
    getScores(leaderboard_scores, filepath);
    char leaderboard_initials[LEADERBOARD_POSITIONS][INITIALS_MAXLEN];
    getInitials(leaderboard_initials, filepath);

    FILE *new_leaderboard = fopen(filepath, "w"); //Open for writing

    // Iterate through scores and initials arrays.
    for (int i = 0; i < LEADERBOARD_POSITIONS; i++) {
        // If this score is greater than the current score in the leaderboard, write it in.
        if (score > leaderboard_scores[i] && written == false) {
            written = true; // Prevent repeats.
            fprintf(new_leaderboard, "%s %d\n", initials, score);
            i--; // We still need to write the original score at this index in after. Shift by 1.
        }
        else if (i < LEADERBOARD_POSITIONS-1) {
            // Write in a previous score.
            fprintf(new_leaderboard, "%c%c%c %d\n", leaderboard_initials[i][0], leaderboard_initials[i][1], leaderboard_initials[i][2], leaderboard_scores[i]);
        } 
    }
    fclose(new_leaderboard);
}