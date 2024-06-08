/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** get_lines_between
*/

#include "../../include/sbml.h"

static void handle_between(int in_between, char **between, char *line, int *j)
{
    if (in_between) {
        between[*j] = strdup(line);
        *j = *j + 1;
    }
}

static void handle_start_in_between(int *in_between, char *sep, char *res)
{
    if (!*in_between && strncmp(sep, res, strlen(sep)) == 0)
            *in_between = 1;
}

char **get_lines_between(char **lines, char *sep1, char *sep2)
{
    char **between = malloc(sizeof(char *) * (get_word_array_len(lines) + 1));
    char *res;
    int in_between = 0;
    int j = 0;

    for (int i = 0; lines[i]; i++) {
        res = get_str_between_sep(lines[i], '<', '>');
        if (res == NULL)
            continue;
        if (in_between && strncmp(sep2, res, strlen(sep2)) == 0){
            free(res);
            break;
        }
        handle_between(in_between, between, lines[i], &j);
        handle_start_in_between(&in_between, sep1, res);
        free(res);
        res = NULL;
    }
    between[j] = NULL;
    return between;
}
