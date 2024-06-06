/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** utils
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *get_str_between_sep(const char *str, char sep1, char sep2)
{
    int i;
    int j = 0;
    char *value = NULL;

    for (i = 0; str[i] != sep1 && str[i] != '\0'; i++);
    if (str[i] == '\0')
        return NULL;
    value = malloc(sizeof(char *) * strlen(str));
    for (i += 1; str[i] != sep2 && str[i] != '\0'; i++) {
        value[j] = str[i];
        j++;
    }
    value[j + 1] = '\0';
    if (str[i] == '\0') {
        free(value);
        return NULL;
    }
    return value;
}

void print_word_array(char **array)
{
    for (int i = 0; array[i]; i++)
        printf("%s\n", array[i]);
}

int get_word_array_len(char **array)
{
    int i;

    for (i = 0; array[i]; i++);
    return i;
}

void free_word_array(char **array)
{
    for (int i = 0; array[i]; i++)
        free(array[i]);
    free(array);
}
