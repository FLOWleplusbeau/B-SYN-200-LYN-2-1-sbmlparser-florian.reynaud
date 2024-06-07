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

static enum search_type get_search_type(sbml_t *parser)
{
    if (is_compartement(parser))
        return COMPARTEMENT;
    return NONE;
}

void do_search(sbml_t *parser)
{
    enum search_type type = get_search_type(parser);

    switch (type) {
        case COMPARTEMENT:
            return print_species_in_comp(parser, parser->id);
        default:
            return print_species_all(parser);
    }
}
