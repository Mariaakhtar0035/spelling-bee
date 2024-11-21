#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int wordValidation(char input[], char scramble[]){
    //takes in char arrays and returns point value given to player for the word they entered
    //if word is invalid, returns 0 

    //check middle index in scramble for inclusion - center hexagon

    int ilen = strlen(input);
    int slen = strlen(scramble);

    //print statements for testing - delete later
    printf("%d\n", ilen);
    printf("%d\n", slen);

    printf("%s\n", input);
    printf("%s\n", scramble);

    //checks word against scramble to ensure all chars in input are in scramble
    for (int i=0; i<ilen; i++){ 
        if (strchr(scramble, input[i]) == NULL){
            printf("No match found!");
            return 0;
        }
    }

    //check that center pentagon is present in the word
    if (strchr(input, scramble[slen/2]) == NULL){
        printf("Center letter not present!");
        return 0;
    }

    //if all checks passed, return ilen
    printf("match found!");
    return ilen;

    //dictionary check should be added next
}

int main(){
    static char input[] = "lean";
    static char scramble[] = "naiegzl";
    //char *p;
    //p=input;
    //char *s;
    //s=scramble;

    wordValidation(input,scramble);
}