#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int wordValidation(char input[], char scramble[]){
    //make copies of strings instead of altering them directly
    //check 3rd index in scramble for inclusion (D)

    int ilen = strlen(input);
    int slen = strlen(scramble);
//    char *temp;
//    temp = scramble[0];

    printf("%d\n", ilen);
    printf("%d\n", slen);

    printf("%s\n", input);
    printf("%s\n", scramble);
//    printf("%s\n", temp);
    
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

    //dictionary check should be added next

    //if all checks passed, return ilen
    printf("match found!");
    return ilen;

    //if (strcmp(input[i],scramble[j] == 0){
                
    //            return 0;
    //        }

    //if (){

    //}

    //else {

    //}
}

int main(){
    static char input[] = "lean";
    static char scramble[] = "naiegzl";
    char *p;
    p=input;
    char *s;
    s=scramble;

    wordValidation(input,scramble);
}