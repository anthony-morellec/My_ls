#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
#include <dirent.h>

int my_strcmp(char *char1, char *char2) {
    int length = 0;
    int check = 0;

    for (length = 0; char1[length] != 0 && char2[length] != 0; length++) {
        if (char1[length] == char2[length]) {
            check++;
        }
    }
    
    if (check == length) {
        return 0;
    }

    return 1;
}

int main(int ac, char** av) {
    // struct stat u;
    // stat("test", &u);

    // if (stat("test", &u) == -1) {
    //     printf("error");
    //     return 0;
    // }

    // printf("Taille : %ld octets\n", (long) u.st_size);

    DIR *dir = opendir(".");
    if (dir == NULL) {
        printf("Erreur opendir");
        return 0;
    }

    struct dirent *entry;

    if (ac > 1) {
        for (int av_index = 1; av_index < ac; av_index++) {
            if (my_strcmp(av[av_index], "-a") == 0) {
                while ((entry = readdir(dir)) != NULL) {
                    if (entry->d_name[0] == '.') {
                        printf("%s\n", entry->d_name);
                    }
                }
            }
            else if (my_strcmp(av[av_index], "-t") == 0) {
            }
            else {
                DIR *directory = opendir(av[av_index]);
                if (directory == NULL) {
                    printf("No such directory");
                    return 0;
                }

                while ((entry = readdir(directory)) != NULL) {
                    if (entry->d_name[0] != '.') {
                        printf("%s\n", entry->d_name);
                    }
                }
                closedir(directory);
            }
        }
    }
    else {
        while ((entry = readdir(dir)) != NULL) {
            if (entry->d_name[0] != '.') {
                printf("%s\n", entry->d_name);
            }
        }
    }
    

    closedir(dir);

    return 0;
}