/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** requirement
*/

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

static int is_char_alpha(char c)
{
    if (c >= 'A' && c <= 'Z')
        return 1;
    if (c >= 'a' && c <= 'z')
        return 1;
    if (c >= '0' && c <= '9')
        return 1;
    return 0;
}

static int my_strlen_sep(const char *str)
{
    int i;

    for (i = 0; is_char_alpha(str[i]); i++);
    return i;
}

static char *my_strndup(const char *str, int n)
{
    char *dup = NULL;

    if (n <= 0)
        return NULL;
    dup = malloc(sizeof(char) * (n + 1));
    for (int i = 0; i < n; i++)
        dup[i] = str[i];
    dup[n] = '\0';
    return dup;
}

static int get_nb_separator(char const *str)
{
    int nb = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (!is_char_alpha(str[i]))
            nb++;
    }
    return nb;
}


char **my_str_to_word_array_synthesis(char const *str)
{
    char **array = malloc(sizeof(char *) * (get_nb_separator(str) + 2));
    int i = 0;
    int j = 0;
    int len = 0;

    while (str[j]) {
        len = my_strlen_sep(&str[j]);
        if (len <= 0){
            j++;
            continue;
        }
        array[i] = my_strndup(&str[j], len);
        j += len;
        i++;
    }
    array[i] = NULL;
    return array;
}
