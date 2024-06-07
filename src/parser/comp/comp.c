/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** comp
*/

#include "../../../include/sbml.h"
#include <stdlib.h>
#include <string.h>

static void get_name(comp_t *comp, char *value_line)
{
    char *value;

    if (strncmp(value_line, "name", strlen("name")) == 0) {
        value = get_str_between_sep(value_line, '"', '"');
        strcpy(comp->name, value);
        free(value);
    }
}

static void get_id(comp_t *comp, char *value_line)
{
    char *value;

    if (strncmp(value_line, "id", strlen("id")) == 0) {
        value = get_str_between_sep(value_line, '"', '"');
        strcpy(comp->id, value);
        free(value);
    }
}

static void add_comp(sbml_t *parser, char **values)
{
    comp_t *comp;

    if (strcmp(values[0], "compartment") != 0)
        return;
    comp = malloc(sizeof(comp_t));
    for (int i = 1; values[i]; i++) {
        get_name(comp, values[i]);
        get_id(comp, values[i]);
    }
    comp->next = parser->comp;
    parser->comp = comp;
}

void print_comp(comp_t *comp_head)
{
    comp_t *comp = comp_head;

    while (comp) {
        printf("name = %s\nid = %s\n\n", comp->name, comp->id);
        comp = comp->next;
    }
}

comp_t *get_comp_by_id(comp_t *comp_head, char *id)
{
    comp_t *comp = comp_head;

    while (comp) {
        if (strcmp(id, comp->id) == 0)
            return comp;
        comp = comp->next;
    }
    return comp;
}

void free_comp(comp_t *comp_head)
{
    comp_t *comp = comp_head;
    comp_t *next;

    while (comp) {
        next = comp->next;
        free(comp);
        comp = next;
    }
}

void parse_comp(sbml_t *parser)
{
    char **lines = get_lines_between(parser->file_lines, "listOfCompartments",
        "/listOfCompartments");
    char *value;
    char **values;

    for (int i = 0; lines[i]; i++) {
        value = get_str_between_sep(lines[i], '<', '>');
        values = my_str_to_word_array_tags(value);
        add_comp(parser, values);
        free(value);
        free_word_array(values);
    }
    free_word_array(lines);
}
