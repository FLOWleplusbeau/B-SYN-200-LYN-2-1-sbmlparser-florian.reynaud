/*
** EPITECH PROJECT, 2024
** B-SYN-200-LYN-2-1-sbmlparser-florian.reynaud
** File description:
** final_print
*/

#include "../../include/sbml.h"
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

    printf("List of species in compartment %s\n", comp_id);
    while (specie) {
        if (strcmp(specie->comp_name, comp_id) == 0)
            printf("->%s\n", specie->name);
        specie = specie->next;
    }
}
