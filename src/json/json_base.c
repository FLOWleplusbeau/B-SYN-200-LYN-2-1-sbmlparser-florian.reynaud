/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** json
*/

#include "../../include/sbml.h"
#include <stdio.h>
#include <string.h>

static int comp_list_cond(comp_t *comp, char *id, char **ids)
{
    if (id){
        if (strcmp(comp->id, id) == 0)
            return 1;
        return 0;
    }
    if (!ids)
        return 1;
    for (int i = 0; ids[i]; i++) {
        if (strcmp(comp->id, ids[i]) == 0)
            return 1;
    }
    return 0;
}

static void single_json_compartment(comp_t *comp)
{
    printf("\t{\n");
    printf("\t\t\"id\": \"%s\",\n", comp->id);
    printf("\t\t\"name\": \"%s\"\n", comp->name);
    printf("\t}");
    if (comp->next)
        printf(",");
    printf("\n");
}

void json_compartment_list(comp_t *comp_head, char *id, char **ids)
{
    comp_t *comp = comp_head;

    printf("\"listOfCompartments\": [\n");
    while (comp) {
        if (comp_list_cond(comp, id, ids)) {
            single_json_compartment(comp);
        }
        comp = comp->next;
    }
    printf("]");
}

static int species_list_cond(specie_t *specie, char *id, char **ids)
{
    if (id){
        if (strcmp(specie->id, id) == 0)
            return 1;
        return 0;
    }
    if (!ids)
        return 1;
    for (int i = 0; ids[i]; i++) {
        if (strcmp(specie->id, ids[i]) == 0)
            return 1;
    }
    return 0;
}

static void single_json_specie(specie_t *specie)
{
    printf("\t{\n");
    printf("\t\t\"compartment\": \"%s\",\n", specie->comp_name);
    printf("\t\t\"id\": \"%s\",\n", specie->id);
    printf("\t\t\"name\": \"%s\"\n", specie->name);
    printf("\t}");
    if (specie->next)
        printf(",");
    printf("\n");
}

void json_species_list(specie_t *specie_head, char *id, char **ids)
{
    specie_t *specie = specie_head;

    printf("\"listOfSpecies\": [\n");
    while (specie) {
        if (species_list_cond(specie, id, ids)) {
            single_json_specie(specie);
        }
        specie = specie->next;
    }
    printf("]");
}

static int reactions_list_cond(react_t *react, char *id, char **ids)
{
    if (id){
        if (strcmp(react->id, id) == 0)
            return 1;
        return 0;
    }
    if (!ids)
        return 1;
    for (int i = 0; ids[i]; i++) {
        if (strcmp(react->id, ids[i]) == 0)
            return 1;
    }
    return 0;
}

static void single_json_react(react_t *react, char *comp_id)
{
    printf("\t{\n");
    if (comp_id)
        printf("\t\t\"compartment\": \"%s\",\n", comp_id);
    printf("\t\t\"id\": \"%s\",\n", react->id);
    printf("\t\t\"name\": \"%s\",\n", react->name);
    if (react->reversible)
        printf("\t\t\"reversible\": \"true\"\n");
    else
        printf("\t\t\"reversible\": \"false\"\n");
    printf("\t}");
    if (react->next)
        printf(",");
    printf("\n");
}

void json_reactions_list(react_t *react_head, char *id, char **ids,
    char *comp_id)
{
    react_t *react = react_head;

    printf("\"listOfReactions\": [\n");
    while (react) {
        if (reactions_list_cond(react, id, ids)) {
            single_json_react(react, comp_id);
        }
        react = react->next;
    }
    printf("]");
}
