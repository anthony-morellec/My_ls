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
                printf("error");
                return 0;
            }
        
            // "my_ls" et "." même seconde besoin millisecondes
            if ((entry_list[i][0] > entry_list[i+1][0] && option_index < 2) || (date_mod_fichier1.st_mtimespec.tv_sec < date_mod_fichier2.st_mtimespec.tv_sec && date_mod_fichier1.st_mtimespec.tv_sec != date_mod_fichier2.st_mtimespec.tv_sec && option_index >= 2))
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

int ls_options(char** av/*, struct dirent *entry, DIR *dir*/) {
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
                return 0;
            }
        }
        av_index++;
    }

    return option_index;
}

int main(int ac, char** av) {
    char** dir_list;

    if (ac > 1) {
        int av_index = 3;
        int option_index = ls_options(av);

        int av_index_stock = av_index;

        if (av_index < ac) {
            while (av_index < ac) {
                if (ac - av_index_stock > 1) {
                    printf("%s:\n", av[av_index]);
                }

                DIR *directory = opendir(av[av_index]);
                if (directory == NULL) {
                    printf("No such directory");
                    return 0;
                }

                dir_list = dir_order(directory, option_index);

                for (int i = 0; dir_list[i] != NULL; i++) {
                    printf("%s\n", dir_list[i]);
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
            
            for (int i = 0; dir_list[i] != NULL; i++) {
                printf("%s\n", dir_list[i]);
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
        
        for (int i = 0; dir_list[i] != NULL; i++) {
            if (dir_list[i][0] != '.') { 
                printf("%s\n", dir_list[i]);
            }
        }

        closedir(dir);
    }

    return 0;
}