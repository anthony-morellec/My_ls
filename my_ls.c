#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
#include <dirent.h>

char** dir_alphabetical_order(DIR *dir) {
    struct dirent *entry;

    char **entry_list = malloc(100);
    char* stock;
    int list_length = 0;
    int i = 0;
    int check = 0;

    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] != '.') {
            entry_list[i] = entry->d_name;
            list_length++;
            i++;
        }
    }

    while (check < list_length - 1) {
        check = 0;
        for (int e = 0; entry_list[e] != 0 && entry_list[e+1] != 0 && e < list_length - 1; e++) {
            if (entry_list[e][0] > entry_list[e+1][0])
            {
                stock = entry_list[e+1];
                entry_list[e+1] = entry_list[e];
                entry_list[e] = stock;
            }
            else {
                check++;
            }
        }
    }

    return entry_list;
}

int ls_options(char** av/*, struct dirent *entry, DIR *dir*/) {
    int av_index = 1;

    while (av[av_index] != 0 && av[av_index][0] == '-'){
        for (int av_index_index = 1; av[av_index][av_index_index] != 0; av_index_index++) {
            if (av[av_index][av_index_index] == 'a') {
                printf("-a\n");
            }
            else if (av[av_index][av_index_index] == 't') {
                printf("-t\n");
            }
            else {
                printf("invalid option");
                return 0;
            }
        }
        av_index++;
    }

    return av_index;
}

int main(int ac, char** av) {
    // struct stat u;
    // stat("test", &u);

    // if (stat("test", &u) == -1) {
    //     printf("error");
    //     return 0;
    // }

    // printf("Taille : %ld octets\n", (long) u.st_size);

    // struct dirent *entry;

    char** dir_list;

    if (ac > 1) {
        int av_index = ls_options(av);

        int av_index_stock = av_index;

        while (av_index < ac) {
            if (ac - av_index_stock > 1) {
                printf("%s:\n", av[av_index]);
            }

            DIR *directory = opendir(av[av_index]);
            if (directory == NULL) {
                printf("No such directory");
                return 0;
            }

            dir_list = dir_alphabetical_order(directory);

            for (int i = 0; dir_list[i] != NULL; i++) {
                if (dir_list[i][0] != '.') {
                    printf("%s\n", dir_list[i]);
                }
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

        dir_list = dir_alphabetical_order(dir);
        
        for (int i = 0; dir_list[i] != NULL; i++) {
            if (dir_list[i][0] != '.') { 
                printf("%s\n", dir_list[i]);
            }
        }

        closedir(dir);
    }

    return 0;
}