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
    int length1 = my_strlen(string1);
    char *string_dup = my_strdup(string1);

    for (int i = 0; string2[i] != 0; i++) {
        string_dup[length1 + i] = string2[i];
    }

    printf("string : %s\n\n", string_dup);
    return string_dup;
}

void my_memset(char *buff, char c, int size){
    for (int index = 0 ; index < size ; index += 1) {
        buff[index] = c;
    }
}

void my_bzero(char *buff, int size) {
    my_memset(buff, 0, size);
}