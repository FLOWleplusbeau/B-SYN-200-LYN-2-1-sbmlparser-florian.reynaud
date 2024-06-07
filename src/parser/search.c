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
    }
    return 0;
}

enum search_type get_search_type(sbml_t *parser)
{
    if (is_compartement(parser))
        return COMPARTEMENT;
    return NONE;
}
