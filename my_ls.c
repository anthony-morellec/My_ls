#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
#include <dirent.h>

#ifndef STRUCT_LISTNODE
#define STRUCT_LISTNODE
typedef struct s_listnode
{
    char *val;
    struct s_listnode* next;
} listnode;
#endif

// int my_strcmp(char *char1, char *char2) {
//     int length = 0;
//     int check = 0;

//     for (length = 0; char1[length] != 0 && char2[length] != 0; length++) {
//         if (char1[length] == char2[length]) {
//             check++;
//         }
//     }
    
//     if (check == length) {
//         return 0;
//     }

//     return 1;
// }

struct dirent alphabetical_order(struct dirent dir) {
    
}

int ls_options(char** av, int av_index/*, struct dirent *entry, DIR *dir*/) {
    while (av[av_index] != 0 && av[av_index][0] == '-'){
        for (int av_index_index = 1; av[av_index][av_index_index] != 0; av_index_index++) {
            if (av[av_index][av_index_index] == 'a') {
                // while ((entry = readdir(dir)) != NULL) {
                //     if (entry->d_name[0] == '.') {
                //         printf("%s\n", entry->d_name);
                //     }
                // }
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

    struct dirent *entry;

    if (ac > 1) {
        int av_index = ls_options(av, 1/*, entry, dir*/);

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

            alphabetical_order(readdir(directory));

            while ((entry = readdir(directory)) != NULL) {
                if (entry->d_name[0] != '.') {
                    printf("%s\n", entry->d_name);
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

        while ((entry = readdir(dir)) != NULL) {
            if (entry->d_name[0] != '.') {
                printf("%s\n", entry->d_name);
            }
        }

        closedir(dir);
    }

    return 0;
}