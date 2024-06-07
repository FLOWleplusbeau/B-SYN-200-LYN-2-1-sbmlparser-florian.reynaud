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
        printf("ref: %s\n", ref->specie_name);
        printf("id  : %s\n", id);
        if (strcmp(ref->specie_name, id) == 0)
            return 1;
        ref = ref->next;
    }
    return 0;
}

static int get_react_id_by_species_id_cond(react_t *react , char **s_ids)
{
    for (int i = 0; s_ids[i]; i++) {
        printf("%i | %s\n", i, s_ids[i]);
        printf("%s\n\n", react->id);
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
