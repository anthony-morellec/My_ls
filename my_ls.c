#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
#include <dirent.h>

char** dir_order(DIR *dir, int option_index) {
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
        
        while (entry_list[i] != NULL && entry_list[i+1] != NULL) {
            stat(entry_list[i], &date_mod_fichier1);
            stat(entry_list[i+1], &date_mod_fichier2);

            if (stat(entry_list[i], &date_mod_fichier1) == -1 || stat(entry_list[i+1], &date_mod_fichier2) == -1) {
                printf("error\n");
                printf("%p\n", entry_list[i]);
                printf("%d\n", stat(entry_list[i+1], &date_mod_fichier2));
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

int main(int ac, char** av) {
    char** dir_list = malloc(100);

    if (ac > 1) {
        int av_index = ls_index(av);
        int option_index = ls_options(av);

        if (option_index == -1) {
            return 0;
        }

        int av_index_stock = av_index;

        if (av_index < ac) {
            while (av_index < ac) {
                if (ac - av_index_stock > 1) {
                    printf("%s:\n", av[av_index]);
                }

                DIR *directory = opendir(av[av_index]);
                if (directory == NULL) {
                    printf("%s\n", av[av_index]);
                    printf("No such directory");
                    return 0;
                }

                dir_list = dir_order(directory, option_index);

                if (dir_list == NULL) {
                    return 0;
                }
                
                printf("%p\n", dir_list);
                for (int directory_index = 0; dir_list[directory_index] != NULL; directory_index++) {
                    printf("%s\n", dir_list[directory_index]);
                }
                
                closedir(directory);

                if (ac - av_index > 1) {
                    printf("\n");
                }
                av_index++;
            }
        }
        else {
            DIR *dir = opendir(".");
            if (dir == NULL) {
                printf("Erreur opendir");
                return 0;
            }

            dir_list = dir_order(dir, option_index);
            
            if (dir_list == NULL) {
                return 0;
            }

            printf("%p\n", dir_list);
            for (int option_dir_index = 0; dir_list[option_dir_index] != NULL; option_dir_index++) {
                printf("%s\n", dir_list[option_dir_index]);
            }

            closedir(dir);
        }
    }
    else {
        DIR *dir = opendir(".");
        if (dir == NULL) {
            printf("Erreur opendir");
            return 0;
        }

        dir_list = dir_order(dir, 0);
        
        if (dir_list == NULL) {
            return 0;
        }

        for (int dir_index = 0; dir_list[dir_index] != NULL; dir_index++) {
            if (dir_list[dir_index][0] != '.') { 
                printf("%s\n", dir_list[dir_index]);
            }
        }

        closedir(dir);
    }

    return 0;
}