#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
#include <dirent.h>
#include "ls_function.h"

int main(int ac, char** av) {
    char** dir_list;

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