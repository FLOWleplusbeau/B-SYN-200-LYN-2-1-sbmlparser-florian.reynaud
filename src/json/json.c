/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** json
*/

#include "../../include/sbml.h"
#include <stdio.h>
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
