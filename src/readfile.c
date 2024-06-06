/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** readfile
*/

#include "../include/sbml.h"
#include <stdio.h>
#include <stdlib.h>

char **get_all_lines(const char *filepath)
{
    char *contents = NULL;
    size_t len = 0;
    int nb_line = 1;
    FILE *input_file = fopen(filepath, "r");
    char **lines = malloc(sizeof(char *) * nb_line);

    if (!input_file)
        exit(84);
    while (getline(&contents, &len, input_file) != -1) {
        nb_line++;
        lines = realloc(lines, sizeof(char *) * nb_line);
        lines[nb_line - 2] = strdup(contents);
    }
    free(contents);
    lines[nb_line - 1] = NULL;
    fclose(input_file);
    return lines;
}
