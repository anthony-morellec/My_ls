int my_strlen(char* str) {
    int length = 0;

    for (length = 0; str[length] != 0; length++);

    return length;
}

char *my_strdup(char* string) {
    char *copy = malloc(my_strlen(string));
    if (copy == NULL) return NULL;
    
    for (int index = 0; string[index] != 0; index++) {
        copy[index] = string[index];
    }

    return copy;
}

char *my_strcat(char *string1, char *string2) {
    int length = my_strlen(string1);
    char *string_dup = my_strdup(string1);

    for (int i = 0; string2[i] != 0; i++) {
        string_dup[length + i] = string2[i];
    }

    printf("string : %s\n\n", string_dup);
    return string_dup;
}

char** dir_order(DIR *dir, char *dir_string, int option_index) {
    struct dirent *entry;

    char **entry_list = malloc(100);
    char* stock;
    int list_length = 0;
    int i = 0;
    int check = 0;

    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] != '.' || option_index == 1 || option_index == 3) {
            entry_list[i] = entry->d_name;
            list_length++;
            i++;
        }
    }

    while (check < list_length - 1) {
        check = 0;
        i = 0;
        struct stat date_mod_fichier1;
        struct stat date_mod_fichier2;

        while (entry_list[i] != NULL && entry_list[i+1] != NULL && i < list_length - 1) {
            char *entry_string1 = my_strcat(my_strcat(dir_string, "/"), entry_list[i]);
            printf("entry_string1 : %s\n\n", entry_string1);

            char *entry_string2 = my_strcat(my_strcat(dir_string, "/"), entry_list[i+1]);

            printf("entry_string1 : %s\n\n", entry_string1);
            printf("entry_string2 : %s\n\n", entry_string2);

            stat(entry_string1, &date_mod_fichier1);
            stat(entry_string2, &date_mod_fichier2);
            
            if (stat(entry_string1, &date_mod_fichier1) == -1 || stat(entry_string2, &date_mod_fichier2) == -1) {
                printf("error\n");
                return 0;
            }
        
            //                      alphabéthique                                                                                                   date de modification seconde                                                                                                                                       date de modification nanoseconde
            if ((entry_list[i][0] > entry_list[i+1][0] && option_index < 2) || (((date_mod_fichier1.st_mtimespec.tv_sec < date_mod_fichier2.st_mtimespec.tv_sec && date_mod_fichier1.st_mtimespec.tv_sec != date_mod_fichier2.st_mtimespec.tv_sec) || (date_mod_fichier1.st_mtimespec.tv_sec == date_mod_fichier2.st_mtimespec.tv_sec && date_mod_fichier1.st_mtimespec.tv_nsec < date_mod_fichier2.st_mtimespec.tv_nsec)) && option_index >= 2))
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