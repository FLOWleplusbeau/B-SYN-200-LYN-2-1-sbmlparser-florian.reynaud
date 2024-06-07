/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** ids
*/

#include "../../include/sbml.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char **get_specie_id_by_comp(specie_t *specie_head, char *comp_id)
{
    specie_t *specie = specie_head;
    char **ids = malloc(sizeof(char *));
    int len = 1;

    while (specie) {
        if (strcmp(specie->comp_name, comp_id) == 0) {
            ids[len - 1] = strdup(specie->id);
            len++;
            ids = realloc(ids, sizeof(char *) * len);
        }
        specie = specie->next;
    }
    ids[len - 1] = NULL;
    return ids;
}

static int is_ref_specie_id(s_ref_t *ref_head, char *id)
{
    s_ref_t *ref = ref_head;

    while (ref) {
        if (strcmp(ref->specie_name, id) == 0)
            return 1;
        ref = ref->next;
    }
    return 0;
}

static int get_react_id_by_species_id_cond(react_t *react, char **s_ids)
{
    for (int i = 0; s_ids[i]; i++) {
        if (is_ref_specie_id(react->react, s_ids[i]))
            return 1;
        if (is_ref_specie_id(react->prod, s_ids[i]))
            return 1;
    }
    return 0;
}

char **get_react_id_by_species_id(react_t *react_head, char **s_ids)
{
    react_t *react = react_head;
    char **ids = malloc(sizeof(char *));
    int len = 1;

    while (react) {
        if (get_react_id_by_species_id_cond(react, s_ids)) {
            ids[len - 1] = strdup(react->id);
            len++;
            ids = realloc(ids, sizeof(char *) * len);
        }
        react = react->next;
    }
    ids[len - 1] = NULL;
    return ids;
}

static int get_specie_id_by_react_comp(specie_t *specie, react_t *react)
{
    s_ref_t *ref;

    ref = react->react;
    while (ref) {
        if (strcmp(ref->specie_name, specie->id) == 0)
            return 1;
        ref = ref->next;
    }
    ref = react->prod;
    while (ref) {
        if (strcmp(ref->specie_name, specie->id) == 0)
            return 1;
        ref = ref->next;
    }
    return 0;
}

char **get_specie_id_by_react(specie_t *specie_head, react_t *react)
{
    specie_t *specie = specie_head;
    char **ids = malloc(sizeof(char *));
    int len = 1;

    while (specie) {
        if (get_specie_id_by_react_comp(specie, react)) {
            ids[len - 1] = strdup(specie->id);
            len++;
            ids = realloc(ids, sizeof(char *) * len);
        }
        specie = specie->next;
    }
    ids[len - 1] = NULL;
    return ids;
}

int get_comp_id_by_species_id_cond(comp_t *comp, char **s_ids, sbml_t *parser)
{
    specie_t *specie;

    for (int i = 0; s_ids[i]; i++) {
        specie = get_specie_by_id(parser->species, s_ids[i]);
        if (!specie)
            continue;
        if (strcmp(specie->comp_name, comp->id) == 0)
            return 1;
    }
    return 0;
}

char **get_comp_id_by_species_ids(comp_t *comp_head, char **s_ids,
    sbml_t *parser)
{
    comp_t *comp = comp_head;
    char **ids = malloc(sizeof(char *));
    int len = 1;

    while (comp) {
        if (get_comp_id_by_species_id_cond(comp, s_ids, parser)) {
            ids[len - 1] = strdup(comp->id);
            len++;
            ids = realloc(ids, sizeof(char *) * len);
        }
        comp = comp->next;
    }
    ids[len - 1] = NULL;
    return ids;
}
