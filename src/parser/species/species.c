/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** comp
*/

#include "../../../include/sbml.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void get_name(specie_t *specie, char *value_line)
{
    char *value;

    if (strncmp(value_line, "name", strlen("name")) == 0) {
        value = get_str_between_sep(value_line, '"', '"');
        strcpy(specie->name, value);
        free(value);
    }
}

static void get_id(specie_t *specie, char *value_line)
{
    char *value;

    if (strncmp(value_line, "id", strlen("id")) == 0) {
        value = get_str_between_sep(value_line, '"', '"');
        strcpy(specie->id, value);
        free(value);
    }
}

static void get_comp(specie_t *specie, char *value_line, sbml_t *parser)
{
    char *value;

    if (strncmp(value_line, "compartment", strlen("compartment")) == 0) {
        value = get_str_between_sep(value_line, '"', '"');
        strcpy(specie->comp_name, value);
        specie->comp = get_comp_by_id(parser->comp, value);
        free(value);
    }
}

static void add_specie(sbml_t *parser, char **values)
{
    specie_t *specie;

    if (strcmp(values[0], "species") != 0)
        return;
    specie = malloc(sizeof(specie_t));
    for (int i = 1; values[i]; i++) {
        get_name(specie, values[i]);
        get_id(specie, values[i]);
        get_comp(specie, values[i], parser);
    }
    specie->next = parser->species;
    parser->species = specie;
}

specie_t *get_specie_by_id(specie_t *specie_head, char *id)
{
    specie_t *specie = specie_head;

    while (specie) {
        if (strcmp(specie->id, id) == 0)
            return specie;
        specie = specie->next;
    }
    return NULL;
}

void print_specie(specie_t *specie_head)
{
    specie_t *specie = specie_head;

    while (specie) {
        printf("name = %s\nid = %s\n", specie->name, specie->id);
        printf("compartment = %s\ncomp_p = %p\n\n", specie->comp_name,
            specie->comp);
        specie = specie->next;
    }
}

void free_specie(specie_t *specie_head)
{
    specie_t *specie = specie_head;
    specie_t *next;

    while (specie) {
        next = specie->next;
        free(specie);
        specie = next;
    }
}

void parse_specie(sbml_t *parser)
{
    char **lines = get_lines_between(parser->file_lines, "listOfSpecies",
        "/listOfSpecies");
    char *value;
    char **values;

    for (int i = 0; lines[i]; i++) {
        value = get_str_between_sep(lines[i], '<', '>');
        values = my_str_to_word_array_tags(value);
        add_specie(parser, values);
        free(value);
        free_word_array(values);
    }
    free_word_array(lines);
}
