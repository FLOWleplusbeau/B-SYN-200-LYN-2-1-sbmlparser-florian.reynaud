/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** refs
*/

#include "../../../include/sbml.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void get_stoichiometry(s_ref_t *ref, char *value_line)
{
    char *value;

    if (strncmp(value_line, "stoichiometry", strlen("stoichiometry")) == 0) {
        value = get_str_between_sep(value_line, '"', '"');
        ref->stochiometry = atoi(value);
        free(value);
    }
}

static void get_specie(s_ref_t *ref, char *value_line)
{
    char *value;

    if (strncmp(value_line, "specie", strlen("specie")) == 0) {
        value = get_str_between_sep(value_line, '"', '"');
        strcpy(ref->specie_name, value);
        free(value);
    }
}

static void add_ref(react_t *react, char **values, char **lines, int rea)
{
    s_ref_t *ref;

    if (strcmp(values[0], "speciesReference") != 0)
        return;
    ref = malloc(sizeof(s_ref_t));
    for (int i = 1; values[i]; i++) {
        get_stoichiometry(ref, values[i]);
        get_specie(ref, values[i]);
    }
    if (rea){
        ref->next = react->react;
        react->react = ref;
    } else {
        ref->next = react->prod;
        react->prod = ref;
    }
}

void print_ref(s_ref_t *ref_head)
{
    s_ref_t *ref = ref_head;

    while (ref) {
        printf("specie = %s id = %d\n", ref->specie_name,
            ref->stochiometry);
        ref = ref->next;
    }
}

void free_ref(s_ref_t *ref_head)
{
    s_ref_t *ref = ref_head;
    s_ref_t *next;

    while (ref) {
        next = ref->next;
        free(ref);
        ref = next;
    }
}

static void parse_rea(react_t *react, char **base_lines)
{
    char **lines = get_lines_between(base_lines, "listOfReactants",
        "/listOfReactants");
    char *value;
    char **values;

    for (int i = 0; lines[i]; i++) {
        value = get_str_between_sep(lines[i], '<', '>');
        values = my_str_to_word_array_tags(value);
        add_ref(react, values, lines, 1);
        free(value);
        free_word_array(values);
    }
    free_word_array(lines);
}

static void parse_prod(react_t *react, char **base_lines)
{
    char **lines = get_lines_between(base_lines, "listOfProducts",
        "/listOfProducts");
    char *value;
    char **values;

    for (int i = 0; lines[i]; i++) {
        value = get_str_between_sep(lines[i], '<', '>');
        values = my_str_to_word_array_tags(value);
        add_ref(react, values, lines, 0);
        free(value);
        free_word_array(values);
    }
    free_word_array(lines);
}

void parse_ref(react_t *react, char **base_lines, int i)
{
    char **lines = malloc(sizeof(char *) * get_word_array_len(base_lines));
    char *value;
    int j = 0;

    for (i = i + 1; base_lines[i]; i++) {
        value = strstr(base_lines[i], "<");
        if (strncmp(value, "</reaction>", strlen("</reaction>")) == 0)
            break;
        lines[j] = strdup(base_lines[i]);
        j++;
    }
    lines[j] = NULL;
    parse_rea(react, lines);
    parse_prod(react, lines);
    free_word_array(lines);
}
