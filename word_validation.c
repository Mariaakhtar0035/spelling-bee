#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "spellingbee.h"

/** wordvalidation: checks if word is valid and is made up of only letters in scramble
 *  input: user inputted string, character scramble string
 *  returns: int value of the amount of points gained from the users guess
 */
 
int wordValidation(char input[], char scramble[]){
    //takes in char arrays and returns point value given to player for the word they entered
    //if word is invalid, returns 0 
    //check middle index in scramble for inclusion - center hexagon
    //should add bonus point conditions and checks, as well as duplicate word check in final deliverable

    int ilen = strlen(input);
    int slen = strlen(scramble);
    int valid = 0;
    int minlen = 4;

    //print statements for testing - delete later
    printf("%d\n", ilen);
    printf("%d\n", slen);

    printf("%s\n", input);
    printf("%s\n", scramble);

    //checks word matches min word length
    if (ilen < minlen){
        printf("word contains less than %d letters!", minlen); //just for testing
        return 0;
    }

    //checks word against scramble to ensure all chars in input are in scramble
    for (int i=0; i<ilen; i++){ 
        if (strchr(scramble, input[i]) == NULL){
            printf("No match found!"); //just for testing
            return 0;
        }
    }

    //check that center hexagon is present in the word
    if (strchr(input, scramble[slen/2]) == NULL){
        printf("Center letter not present!"); //just for testing
        return 0;
    }

    //dictionary check
    FILE *dict_file = fopen("./valid_words.txt", "r");
    if (dict_file == NULL){ 
        return NULL;
    }

    char word[1000];
    while (fgets(word, sizeof(word), dict_file) != NULL) {
        word[strcspn(word, "\r\n")] = 0; //must disinclude carriage return and newline from word before comparing
        if (strcmp(input,word) == 0){
            valid = 1;
            break;
        }
    }

    //if all checks passed, return ilen
    if (valid == 1){
        printf("match found!"); //just for testing
        return ilen;
    }

    else{
        printf("word not in dictionary!"); //just for testing
        return 0;
    }
}

// int main(){
//     static char input[] = "page";
//     static char scramble[] = "aoepgdy";
//     //char *p;
//     //p=input;
//     //char *s;
//     //s=scramble;

//     wordValidation(input,scramble);
// }
