#include <stdlib.h>
#include <stdio.h>
#include "spellingbee.h"

void printBoard(char *letters) {
    printf("    __\n __/%c \\__\n/%c \\__/%c \\\n\\__/%c \\__/\n/%c \\__/%c \\\n\\__/%c \\__/\n   \\__/\n",
    letters[0], letters[1], letters[2], letters[3], letters[4], letters[5], letters[6]);
}