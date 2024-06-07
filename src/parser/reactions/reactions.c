/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** reactions
*/

#include "../../../include/sbml.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void get_name(react_t *react, char *value_line)
{
    char *value;

    if (strncmp(value_line, "name", strlen("name")) == 0) {
        value = get_str_between_sep(value_line, '"', '"');
        strcpy(react->name, value);
        free(value);
    }
}

static void get_id(react_t *react, char *value_line)
{
    char *value;

    if (strncmp(value_line, "id", strlen("id")) == 0) {
        value = get_str_between_sep(value_line, '"', '"');
        strcpy(react->id, value);
        free(value);
    }
}

static void get_reversible(react_t *react, char *value_line)
{
    char *value;

    if (strncmp(value_line, "reversible", strlen("reversible")) == 0) {
        value = get_str_between_sep(value_line, '"', '"');
        if (strcmp(value, "false") == 0)
            react->reversible = 0;
        else
            react->reversible = 1;
        free(value);
    }
}

static void add_react(sbml_t *parser, char **values, char **lines, int i)
{
    react_t *react;

    if (strcmp(values[0], "reaction") != 0)
        return;
    react = malloc(sizeof(react_t));
    react->prod = NULL;
    react->react = NULL;
    for (int i = 1; values[i]; i++) {
        get_name(react, values[i]);
        get_id(react, values[i]);
        get_reversible(react, values[i]);
    }
    parse_ref(react, lines, i);
    react->next = parser->react;
    parser->react = react;
}

react_t *get_react_by_id(react_t *react_head, char *id)
{
    react_t *react = react_head;

    while (react) {
        if (strcmp(react->id, id) == 0)
            return react;
        react = react->next;
    }
    return NULL;
}

void print_react(react_t *react_head)
{
    react_t *react = react_head;

    while (react) {
        printf("name = %s\nid = %s\n", react->name, react->id);
        printf("reversible = %d\n", react->reversible);
        printf("Reactants\n");
        print_ref(react->react);
        printf("Productions\n");
        print_ref(react->prod);
        react = react->next;
    }
}

void free_react(react_t *react_head)
{
    react_t *react = react_head;
    react_t *next;

    while (react) {
        next = react->next;
        free_ref(react->react);
        free_ref(react->prod);
        free(react);
        react = next;
    }
}

void parse_react(sbml_t *parser)
{
    char **lines = get_lines_between(parser->file_lines, "listOfReactions",
        "/listOfReactions");
    char *value;
    char **values;

    for (int i = 0; lines[i]; i++) {
        value = get_str_between_sep(lines[i], '<', '>');
        values = my_str_to_word_array_tags(value);
        add_react(parser, values, lines, i);
        free(value);
        free_word_array(values);
    }
    free_word_array(lines);
}
