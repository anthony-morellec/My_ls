#include "ls_function.h"

int ls_index(char** av) {
    int av_index = 1;

    while (av[av_index] != 0 && av[av_index][0] == '-'){
        for (int av_index_index = 1; av[av_index][av_index_index] != 0; av_index_index++) {
            if (av[av_index][av_index_index] != 'a' && av[av_index][av_index_index] != 't') {
                return 0;
            }
        }
        av_index++;
    }

    return av_index;
}

int ls_options(char** av) {
    int option_index = 0;
    int av_index = 1;

    while (av[av_index] != 0 && av[av_index][0] == '-'){
        for (int av_index_index = 1; av[av_index][av_index_index] != 0; av_index_index++) {
            if (av[av_index][av_index_index] == 'a') {
                if (option_index == 2) {
                    option_index = 3;
                }
                else {
                    option_index = 1;
                }
            }
            else if (av[av_index][av_index_index] == 't') {
                if (option_index == 1) {
                    option_index = 3;
                }
                else {
                    option_index = 2;
                }
            }
            else {
                printf("invalid option");
                return -1;
            }
        }
        av_index++;
    }

    return option_index;
}

int upper_into_lower(char character) {
    if (character >= 'A' && character <= 'Z') {
        character += 32;
    }

    return character;
}

int alphabetical_order(char *string1, char *string2) {
    int i = 0;

    for (i = 0; upper_into_lower(string1[i]) == upper_into_lower(string2[i]); i++);

    if (upper_into_lower(string1[i]) > upper_into_lower(string2[i])) {
        return 1;
    }

    return 0;
}

char *secure_malloc(int size) {
    printf("size : %d\n\n", size);
    char *buff = malloc(size);
    if (buff == NULL) return NULL;
    my_bzero(buff, size);

    return buff;
}

char** dir_order(DIR *dir, char *dir_string, int option_index) {
    struct dirent *entry;

    char **entry_list = malloc(12 + 1);
    char* stock;
    int list_length = 0;
    int i = 0;
    int check = 0;

    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] != '.' || option_index == 1 || option_index == 3) {
            // printf("i : %d \n\n", i);
            // printf("d_name : %s \n\n", entry->d_name);
            entry_list[i] = my_strdup(entry->d_name);
            // printf("entry_list : %s \n\n", entry_list[i]);
            // printf("len : %d \n\n", my_strlen(entry_list[i]));
            entry_list[i][my_strlen(entry_list[i])] = '\0';
            list_length++;
            i++;
        }
    }

    printf("i : %d\n\n", i);
    entry_list[i + 1] = NULL;

    while (check < list_length - 1) {
        check = 0;
        i = 0;
        struct stat date_mod_fichier1;
        struct stat date_mod_fichier2;

        
        while (entry_list[i] != NULL && entry_list[i+1] != NULL) {

            char *entry_string1 = my_strcat(my_strcat(dir_string, "/"), entry_list[i]);

            // printf("entry_string1 : %s %s\n\n", entry_string1, entry_list[i + 1]);
            
            // printf("DIR-STRING : %s\n\n", dir_string);

            char *entry_string2 = my_strcat(my_strcat(dir_string, "/"), entry_list[i+1]);

            // printf("entry_string1 : %s\n\n", entry_string1);
            // printf("entry_string2 : %s\n\n", entry_string2);

            // printf("entry_list[i] : %s\n\n", entry_list[i]);
            // printf("entry_list[i+1] : %s\n\n", entry_list[i+1]);

            stat(entry_string1, &date_mod_fichier1);
            stat(entry_string2, &date_mod_fichier2);
            
            if (stat(entry_string1, &date_mod_fichier1) == -1 || stat(entry_string2, &date_mod_fichier2) == -1) {
                printf("error\n");
                return 0;
            }
            
            //                      alphabéthique                                                                                                   date de modification seconde                                                                                                                                       date de modification nanoseconde
            if ((alphabetical_order(entry_list[i], entry_list[i+1]) == 1 && option_index < 2) || (((date_mod_fichier1.st_mtimespec.tv_sec < date_mod_fichier2.st_mtimespec.tv_sec && date_mod_fichier1.st_mtimespec.tv_sec != date_mod_fichier2.st_mtimespec.tv_sec) || (date_mod_fichier1.st_mtimespec.tv_sec == date_mod_fichier2.st_mtimespec.tv_sec && date_mod_fichier1.st_mtimespec.tv_nsec < date_mod_fichier2.st_mtimespec.tv_nsec)) && option_index >= 2))
            {
                stock = entry_list[i+1];
                entry_list[i+1] = entry_list[i];
                entry_list[i] = stock;
            }
            else {
                check++;
            }
            i++;
        }
    }

    return entry_list;
}