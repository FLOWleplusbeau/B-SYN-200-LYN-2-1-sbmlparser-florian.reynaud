/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** json
*/

#include "../../include/sbml.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void json_comp(sbml_t *parser, char *id_comp)
{
    char **species_id;
    char **reactions_id;

    species_id = get_specie_id_by_comp(parser->species, id_comp);
    reactions_id = get_react_id_by_species_id(parser->react, species_id);
    printf("{\n");
    json_compartment_list(parser->comp, id_comp, NULL);
    printf(",\n");
    json_reactions_list(parser->react, NULL, reactions_id);
    printf(",\n");
    json_species_list(parser->species, NULL, species_id);
    printf("\n}\n");
    free_word_array(species_id);
    free_word_array(reactions_id);
}

void json_specie(sbml_t *parser, char *id_specie)
{
    specie_t *specie = get_specie_by_id(parser->species, id_specie);
    char **reactions_id;
    char **species_id;

    if (!specie)
        return;
    species_id = malloc(sizeof(char *) * 2);
    species_id[0] = strdup(id_specie);
    species_id[1] = NULL;
    reactions_id = get_react_id_by_species_id(parser->react, species_id);
    printf("{\n");
    json_compartment_list(parser->comp, specie->comp_name, NULL);
    printf(",\n");
    json_species_list(parser->species, id_specie, NULL);
    printf(",\n");
    json_reactions_list(parser->react, NULL, reactions_id);
    printf("\n}\n");
    free_word_array(reactions_id);
    free_word_array(species_id);
}

void json_reaction(sbml_t *parser, char *reaction_id)
{
    react_t *react = get_react_by_id(parser->react, reaction_id);
    char **species_id;
    char **comp_id;

    if (!react)
        return;
    species_id = get_specie_id_by_react(parser->species, react);
    comp_id = get_comp_id_by_species_ids(parser->comp, species_id, parser);
    printf("{\n");
    json_species_list(parser->species, NULL, species_id);
    printf(",\n");
    json_reactions_list(parser->react, reaction_id, NULL);
    printf("\n}\n");
    free_word_array(species_id);
    free_word_array(comp_id);
}
