/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** get_lines_between
*/

#include "../../include/sbml.h"

char **get_lines_between(char **lines, char *sep1, char *sep2)
{
    char **between = malloc(sizeof(char *) * (get_word_array_len(lines) + 1));
    char *values;
    int in_between = 0;
    int j = 0;

    for (int i = 0; lines[i]; i++) {
        values = get_str_between_sep(lines[i], '<', '>');
        if (in_between && strncmp(sep2, values, strlen(sep2)) == 0)
            break;
        if (in_between) {
            between[j] = strdup(lines[i]);
            j++;
        }
        if (!in_between && strncmp(sep1, values, strlen(sep1)) == 0)
            in_between = 1;
        free(values);
        values = NULL;
    }
    between[j] = NULL;
    return between;
}