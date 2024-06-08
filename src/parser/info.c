/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** info
*/

#include "../../include/sbml.h"
#include <stdio.h>

static void parse_info(sbml_t *parser)
{
    parse_comp(parser);
    parse_specie(parser);
    parse_react(parser);
}

static void sort_info(sbml_t *parser)
{
    react_t *react;

    merge_sort_comp(&parser->comp);
    merge_sort_species(&parser->species);
    merge_sort_react(&parser->react);
    react = parser->react;
    while (react) {
        merge_sort_refs(&react->react);
        merge_sort_refs(&react->prod);
        react = react->next;
    }
}

static void rev_info(sbml_t *parser)
{
    react_t *react;

    parser->comp = reverse_comp(parser->comp);
    parser->species = reverse_species(parser->species);
    parser->react = reverse_react(parser->react);
    react = parser->react;
    while (react) {
        react->react = reverse_ref(react->react);
        react->prod = reverse_ref(react->prod);
        react = react->next;
    }
}

static void free_info(sbml_t *parser)
{
    free_comp(parser->comp);
    free_specie(parser->species);
    free_react(parser->react);
}

static void print_info(sbml_t *parser)
{
    printf("Compartement list:\n\n");
    print_comp(parser->comp);
    printf("========\n");
    printf("Species list:\n\n");
    print_specie(parser->species);
    printf("========\n");
    printf("Reactions list:\n\n");
    print_react(parser->react);
    printf("========\n");
}

int get_info(sbml_t *parser)
{
    parse_info(parser);
    if (parser->json)
        rev_info(parser);
    else
        sort_info(parser);
    do_search(parser);
    free_info(parser);
    return 0;
}
