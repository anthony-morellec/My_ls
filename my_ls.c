#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
#include <dirent.h>
#include "ls_function.h"

int main(int ac, char** av) {
    char** dir_list;
    int av_index = 1;
    int dir_index = 0;
    int option_index = 0;

    if (ac > 1) {
        av_index = ls_index(av);
        option_index = ls_options(av);

        if (option_index == -1) {
            return 0;
        }
    }
    
    int av_index_stock = av_index;

    // printf("ac : %d, av_index : %d, dir_index : %d\n\n", ac, av_index, dir_index);

    while (av_index < ac || dir_index < 1) {
        if (ac - av_index_stock > 1) {
            printf("%s:\n\n", av[av_index]);
        }

        DIR *dir;
        char *dir_string = malloc(20);

        if (ac > av_index) {
            // printf("dir index\n\n");
            dir = opendir(av[av_index]);
            dir_string = av[av_index];
        }
        else {
            // printf("dir .\n\n");
            dir = opendir(".");
            dir_string = ".";
        }

        if (dir == NULL) {
            printf("No such dir");
            return 0;
        }

        dir_list = dir_order(dir, dir_string, option_index);

        if (dir_list == NULL) {
            return 0;
        }
        
        for (int dir_index = 0; dir_list[dir_index] != NULL; dir_index++) {
            printf("%s\n", dir_list[dir_index]);
        }
        
        free(dir_list);

        closedir(dir);

        if (ac - av_index > 1) {
            printf("\n");
        }
        av_index++;
        dir_index++;
    }

    return 0;
}