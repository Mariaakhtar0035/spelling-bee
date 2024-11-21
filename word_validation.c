#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int wordValidation(char *input, char *scramble){
    //make copies of strings instead of altering them directly
    //check 3rd letter in scramble for inclusion (D)

    int ilen = strlen(input);
    int slen = strlen(scramble);
    char temp;

    printf("%d\n", ilen);
    printf("%d\n", slen);

    //need to sort both strings first using double loop
    //sorting input word
    for (int i=0; i < ilen-1; i++){
        for (int j=i+1; j < ilen; j++){
            if (*(input+j) < *(input+i)){
                temp = *(input+i);
                *(input+i) = *(input+j);
                *(input+j) = temp;
            }
        }
    }

    printf("%s\n", input);

    //sorting scramble
    for (int i=0; i < slen; i++){
        for (int j=i+1; j < slen; j++){
            if (*(scramble+j) < *(scramble+i)){
                temp = *(scramble+i);
                *(scramble+i) = *(scramble+j);
                *(scramble+j) = temp;
            }
        }
    }

    printf("%s\n", scramble);

    //next, we need to check word against scramble to see if it's valid
    for (int i=0; i<slen; i++){
        for (int j=0; j<ilen; j++){
            if (*(input+j) != *(scramble+j)){
                printf("no match found!");
                return 0;
            }
        }
    }

    //check for correct letter
    //dictionary check should be added next

    //if all checks passed, return ilen
    printf("match found!");
    return ilen;

    //if (strcmp(*(input+i),*(scramble+j) == 0){
                
    //            return 0;
    //        }

    //if (){

    //}

    //else {

    //}
}

int main(){
    static char input[] = "ello";
    static char scramble[] = "olel";
    char *p;
    p=input;
    char *s;
    s=scramble;

    wordValidation(p,s);
}