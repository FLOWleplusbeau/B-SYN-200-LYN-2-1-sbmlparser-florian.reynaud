/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** man
*/

#include "../include/sbml.h"
#include <stdio.h>
#include <stdnoreturn.h>

static void do_help(void)
{
    int fd;
    int bytes_read;
    char buffer[HELP_SIZE];

    fd = open("help.txt", O_RDONLY);
    bytes_read = read(fd, buffer, HELP_SIZE);
    buffer[bytes_read] = '\0';
    printf("%s", buffer);
    printf("\n");
    close(fd);
}

int main(int ac, char **av)
{
    if (ac == 2 && strcmp(av[1], "-h") == 0) {
        do_help();
        return 0;
    }
    if (ac <= 1) {
        return 84;
    }
    return do_parser(ac, av);
}
