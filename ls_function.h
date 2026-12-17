#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
#include <dirent.h>

#ifndef FUNCTION_H
#define FUNCTION_H

#define FLAG_A = 1

void my_memset(char *buff, char c, int size);

void my_bzero(char *buff, int size);

char *secure_malloc(int size);

int my_strlen(char* str);

char *my_strdup(char* string);

char *my_strcat(char *string1, char *string2);

char** dir_order(DIR *dir, char *dir_string, int option_index);

int ls_options(char** av);

int ls_index(char** av);

#endif