/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** search
*/

#include "../../include/sbml.h"

static int is_compartement(sbml_t *parser)
{
    comp_t *comp = parser->comp;

    while (comp) {
        if (strcmp(comp->id, parser->id) == 0)
            return 1;
        comp = comp->next;
    }
    return 0;
}

static int is_species(sbml_t *parser)
{
    specie_t *specie = parser->species;

    while (specie) {
        if (strcmp(specie->id, parser->id) == 0)
            return 1;
        specie = specie->next;
    }
    return 0;
}

static int is_reaction(sbml_t *parser)
{
    react_t *react = parser->react;

    while (react) {
        if (strcmp(react->id, parser->id) == 0)
            return 1;
        react = react->next;
    }
    return 0;
}

static enum search_type get_search_type(sbml_t *parser)
{
    if (parser->id[0] == '\0')
        return NONE;
    if (is_compartement(parser))
        return COMPARTEMENT;
    if (is_species(parser))
        return SPECIES;
    if (is_reaction(parser))
        return REACTION;
    return NONE;
}

void do_search(sbml_t *parser)
{
    enum search_type type = get_search_type(parser);

    switch (type) {
        case COMPARTEMENT:
            return print_species_in_comp(parser, parser->id);
        case SPECIES:
            return print_react_specie(parser, parser->id);
        case REACTION:
            return print_react_all(parser, parser->id);
        default:
            return print_species_all(parser);
    }
}
