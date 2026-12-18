#include "ls_function.h"

int my_strlen(char* str) {
    int length = 0;

    for (length = 0; str[length] != 0; length++);

    return length;
}

char *my_strdup(char* string) {
    char *copy = secure_malloc(my_strlen(string) + 1);
    
    for (int index = 0; string[index] != 0; index++) {
        copy[index] = string[index];
    }

    return copy;
}

char *my_strcat(char *string1, char *string2) {
    int length1 = 0;
    int length2 = 0;
    int i = 0;
    for (length1 = 0; string1[length1] != 0; length1++);
    for (length2 = 0; string2[length2] != 0; length2++);

    char *cpy = malloc(length1 + length2 + 1);

    if (cpy == NULL) {
        return NULL;
    }

    for (int index = 0; string1[index] != 0; index++) {
        cpy[index] = string1[index];
    }

    for (i = 0; string2[i] != 0; i++) {
        cpy[length1 + i] = string2[i];
    }
    cpy[length1 + length2] = '\0';  

    return cpy;
}