#include "ls_function.h"

int my_strlen(char* str) {
    int length = 0;

    for (length = 0; str[length] != 0; length++);

    return length;
}

char *my_strdup(char* string) {
    char *copy = secure_malloc(my_strlen(string));
    
    for (int index = 0; string[index] != 0; index++) {
        copy[index] = string[index];
    }

    return copy;
}

char *my_strcat(char *string1, char *string2) {
    int length = 0;
    int i = 0;
    for (length = 0; string1[length] != 0; length++);

    for (i = 0; string2[i] != 0; i++) {
        string1[length + i] = string2[i];
        printf("string2 : %c\n\n", string2[i]);
    }
    string1[length + i] = '\0';

    printf("string : %s\n\n", string1);
    return string1;
}

void my_memset(char *buff, char c, int size){
    for (int index = 0 ; index < size ; index += 1) {
        buff[index] = c;
    }
}

void my_bzero(char *buff, int size) {
    my_memset(buff, 0, size);
}