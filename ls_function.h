#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
#include <dirent.h>

#ifndef FUNCTION_H
#define FUNCTION_H

// #define FLAG_A = 1

char *secure_malloc(int size);

int my_strlen(char* str);

char *my_strdup(char* string);

char *my_strcat(char *string1, char *string2);

char** dir_order(char *dir, int option_index);

int ls_options(char** av);

int ls_index(char** av);

int lstlen(char *dir_string, int option_index);

char** dir_list(char *dir_string, int option_index);

#endif