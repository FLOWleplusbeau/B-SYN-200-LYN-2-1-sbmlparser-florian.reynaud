/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** final_print
*/

#include "../../include/sbml.h"
#include <stdio.h>
#include <string.h>

void print_species_all(sbml_t *parser)
{
    specie_t *specie = parser->species;

    printf("List of species\n");
    while (specie) {
        printf("->%s\n", specie->name);
        specie = specie->next;
    }
}

void print_species_in_comp(sbml_t *parser, char *comp_id)
{
    specie_t *specie = parser->species;

    if (parser->json)
        return json_comp(parser, comp_id);
    printf("List of species in compartment %s\n", comp_id);
    while (specie) {
        if (strcmp(specie->comp_name, comp_id) == 0)
            printf("->%s\n", specie->name);
        specie = specie->next;
    }
}

static s_ref_t *get_ref_in_react(react_t *react, char *specie_id)
{
    s_ref_t *ref = react->react;

    while (ref) {
        if (strcmp(ref->specie_name, specie_id) == 0)
            return ref;
        ref = ref->next;
    }
    return NULL;
}

void print_react_specie(sbml_t *parser, char *specie_id)
{
    react_t *react = parser->react;
    s_ref_t *ref;

    if (parser->json)
        return json_specie(parser, specie_id);
    printf("List of reactions consuming species %s (quantities)\n", specie_id);
    while (react) {
        ref = get_ref_in_react(react, specie_id);
        if (ref)
            printf("->%s (%i)\n", react->id, ref->stochiometry);
        react = react->next;
    }
}

static void print_react_step(react_t *react)
{
    s_ref_t *ref;

    printf("List of reactants of reaction %s\n", react->id);
    ref = react->react;
    while (ref) {
        printf("->%s\n", ref->specie_name);
        ref = ref->next;
    }
    printf("List of products of reaction %s\n", react->id);
    ref = react->prod;
    while (ref) {
        printf("->%s\n", ref->specie_name);
        ref = ref->next;
    }
}

static void print_react_complete(react_t *react)
{
    s_ref_t *ref;

    ref = react->react;
    while (ref) {
        printf("%i %s", ref->stochiometry, ref->specie_name);
        if (ref->next)
            printf(" + ");
        ref = ref->next;
    }
    if (react->reversible)
        printf(" <-> ");
    else
        printf(" -> ");
    ref = react->prod;
    while (ref) {
        printf("%i %s", ref->stochiometry, ref->specie_name);
        if (ref->next)
            printf(" + ");
        ref = ref->next;
    }
}

void print_react_all(sbml_t *parser, char *react_id)
{
    react_t *react = parser->react;

    if (parser->json)
        return json_reaction(parser, react_id);
    while (react) {
        if (strcmp(react->id, react_id) == 0
            && parser->has_flag_e){
            print_react_complete(react);
            printf("\n");
            return;
        }
        if (strcmp(react->id, react_id) == 0)
            return print_react_step(react);
        react = react->next;
    }
}
