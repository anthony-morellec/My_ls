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
    char *buff = malloc(size);
    if (buff == NULL) return NULL;

    for (int index = 0 ; index < size ; index++) {
        buff[index] = 0;
    }

    return buff;
}

int lstlen(char *dir_string, int option_index) {
    DIR *dir = opendir(dir_string);
    struct dirent *entry;
    int list_length = 0;

    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] != '.' || option_index == 1 || option_index == 3) {
            list_length++;
        }
    }
    closedir(dir);

    return list_length;
}

char** dir_list(char *dir_string, int option_index) {
    DIR *dir = opendir(dir_string);
    struct dirent *entry;
    int list_length = lstlen(dir_string, option_index);
    char **entry_list = malloc(list_length + 1);
    int list_index = 0;

    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] != '.' || option_index == 1 || option_index == 3) {
            entry_list[list_index] = my_strdup(entry->d_name);
            entry_list[list_index][my_strlen(entry_list[list_index])] = '\0';
            list_index++;
        }
    }

    closedir(dir);
    
    entry_list[list_index] = NULL;

    return entry_list;
}

char** dir_order(char *dir, int option_index) {
    int list_length = lstlen(dir, option_index);
    char **entry_list = dir_list(dir, option_index);
    int check = 0;

    while (check < list_length - 1) {
        char* stock;
        int list_index = 0;
        check = 0;
        
        struct stat date_mod_fichier1;
        struct stat date_mod_fichier2;
        // printf("list_index : %d\n\n", list_index);
        // printf("entry_list : %s \n\n", entry_list[list_index]);

        while (entry_list[list_index] != NULL && entry_list[list_index+1] != NULL) {
            char *entry_string1 = my_strcat(my_strcat(dir, "/"), entry_list[list_index]);
            char *entry_string2 = my_strcat(my_strcat(dir, "/"), entry_list[list_index+1]);

            stat(entry_string1, &date_mod_fichier1);
            stat(entry_string2, &date_mod_fichier2);

            if (stat(entry_string1, &date_mod_fichier1) == -1 || stat(entry_string2, &date_mod_fichier2) == -1) {
                printf("error\n");
                return 0;
            }

            //                                       alphabéthique                                                                                                                  date de modification seconde                                                                                                                                       date de modification nanoseconde
            if ((alphabetical_order(entry_list[list_index], entry_list[list_index+1]) == 1 && option_index < 2) || (((date_mod_fichier1.st_mtimespec.tv_sec < date_mod_fichier2.st_mtimespec.tv_sec && date_mod_fichier1.st_mtimespec.tv_sec != date_mod_fichier2.st_mtimespec.tv_sec) || (date_mod_fichier1.st_mtimespec.tv_sec == date_mod_fichier2.st_mtimespec.tv_sec && date_mod_fichier1.st_mtimespec.tv_nsec < date_mod_fichier2.st_mtimespec.tv_nsec)) && option_index >= 2))
            {
                stock = entry_list[list_index+1];
                entry_list[list_index+1] = entry_list[list_index];
                entry_list[list_index] = stock;
            }
            else {
                check++;
            }
            list_index++;

            free(entry_string1);
            free(entry_string2);
        }
    }

    return entry_list;
}